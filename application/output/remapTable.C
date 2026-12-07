/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2026 OpenFOAM Foundation
     \\/     M anipulation  | Copyright (C) 2026 Matthias Niethammer
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://www.gnu.org/licenses/>.

\*---------------------------------------------------------------------------*/

#include "remapTable.H"
#include "OSspecific.H"
#include "Pstream.H"

namespace Foam
{
namespace cyclicRemap
{

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

remapTable::remapTable
(
    const remapSpecification& spec,
    const fileName& tableDir
)
:
    spec_(spec),
    name_(tableDir/"table.dat"),
    osPtr_(),
    integral0_(spec.profiles().size(), scalar(0)),
    productIntegral0_(spec.products().size(), scalar(0))
{
    if (Pstream::master())
    {
        mkDir(tableDir);

        osPtr_.reset(new OFstream(name_));
        osPtr_().precision(17);
    }
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

void remapTable::writeHeader
(
    const fileName& specificationPath,
    const meshData& mdA,
    const meshData& mdB,
    const coverageStatistics& coverageAB,
    const coverageStatistics& coverageBA,
    const label nNonDeterministic
)
{
    if (!Pstream::master())
    {
        return;
    }

    OFstream& os = osPtr_();

    os  << "# cyclicRemap table\n"
        << "# specification " << specificationPath.c_str() << '\n'
        << "# runName " << spec_.runName() << '\n'
        << "# meshA " << spec_.meshA() << '\n'
        << "# meshB " << spec_.meshB() << '\n'
        << "# engine " << spec_.engineName() << '\n'
        << "# nProcs " << Pstream::nProcs() << '\n'
        << "# nCycles " << spec_.nCycles() << '\n'
        << "# writeCycles";
    forAll(spec_.writeCycles(), i)
    {
        os  << ' ' << spec_.writeCycles()[i];
    }
    os  << '\n'
        << "# initialisation " << spec_.initialisationName() << '\n';

    if (spec_.cellAverage())
    {
        os  << "# quadratureLevel " << spec_.quadratureLevel() << '\n';
    }
    else
    {
        os  << "# quadratureLevel not used (pointSample)\n";
    }

    if (spec_.faceAverage())
    {
        os  << "# boundaryValues " << spec_.boundaryValuesName() << '\n';
    }

    if (spec_.intersection())
    {
        os  << "# coverageTolerance " << spec_.coverageTolerance() << '\n';
    }
    else
    {
        os  << "# coverageTolerance not used (nearest)\n";
    }

    forAll(spec_.profiles(), ip)
    {
        spec_.profiles()[ip].write(os);
        os  << '\n';
    }

    forAll(spec_.products(), ip)
    {
        os  << "# product "
            << spec_.profiles()[spec_.products()[ip].first()].name()
            << ' '
            << spec_.profiles()[spec_.products()[ip].second()].name()
            << '\n';
    }

    os  << "# nCellsA " << mdA.nCells() << '\n'
        << "# nCellsB " << mdB.nCells() << '\n'
        << "# volumeA " << mdA.Vtotal() << '\n'
        << "# volumeB " << mdB.Vtotal() << '\n';

    if (spec_.intersection())
    {
        os  << "# coverageAB min " << coverageAB.min
            << " max " << coverageAB.max << '\n'
            << "# coverageBA min " << coverageBA.min
            << " max " << coverageBA.max << '\n';
    }
    else
    {
        os  << "# coverageAB not checked (nearest)\n"
            << "# coverageBA not checked (nearest)\n";
    }

    os  << "# volumeConsistencyA " << mdA.volumeDefect() << '\n'
        << "# volumeConsistencyB " << mdB.volumeDefect() << '\n'
        << "# mapperDeterminism " << nNonDeterministic << '\n';

    if (spec_.cellAverage())
    {
        os  << "# quadratureVolumeA " << mdA.quadratureVolumeDefect() << '\n'
            << "# quadratureVolumeB " << mdB.quadratureVolumeDefect() << '\n'
            << "# quadraturePointsA " << mdA.quadraturePoints() << '\n'
            << "# quadraturePointsB " << mdB.quadraturePoints() << '\n'
            << "# linearCentroidA " << mdA.linearCentroidDefect() << '\n'
            << "# linearCentroidB " << mdB.linearCentroidDefect() << '\n';

        forAll(spec_.profiles(), ip)
        {
            os  << "# quadratureDefect " << spec_.profiles()[ip].name()
                << " A " << mdA.quadratureDefect()[ip]
                << " B " << mdB.quadratureDefect()[ip] << '\n';
        }
    }
    else
    {
        os  << "# quadrature not used (pointSample)\n";
    }

    // The column names
    os  << "half cycle mesh";

    forAll(spec_.profiles(), ip)
    {
        const word& name = spec_.profiles()[ip].name();
        os  << ' ' << name << ".integral"
            << ' ' << name << ".integralDrift"
            << ' ' << name << ".absIntegral"
            << ' ' << name << ".min"
            << ' ' << name << ".max"
            << ' ' << name << ".variance"
            << ' ' << name << ".L1drift"
            << ' ' << name << ".L2drift"
            << ' ' << name << ".LinfDrift"
            << ' ' << name << ".L1err"
            << ' ' << name << ".L2err"
            << ' ' << name << ".LinfErr";
    }

    forAll(spec_.products(), ip)
    {
        const word name
        (
            spec_.profiles()[spec_.products()[ip].first()].name() + "*"
          + spec_.profiles()[spec_.products()[ip].second()].name()
        );
        os  << ' ' << name << ".integral"
            << ' ' << name << ".integralDrift";
    }

    os  << '\n';
}


void remapTable::writeRow
(
    const label half,
    const label cycle,
    const meshData& md,
    const remapRow& row
)
{
    // The baselines of the integral drifts are those of the first row
    if (half == 0)
    {
        forAll(row.metrics, ip)
        {
            integral0_[ip] = row.metrics[ip].integral;
        }

        forAll(row.productIntegrals, ip)
        {
            productIntegral0_[ip] = row.productIntegrals[ip];
        }
    }

    if (!Pstream::master())
    {
        return;
    }

    OFstream& os = osPtr_();

    os  << half << ' ' << cycle << ' ' << md.name();

    forAll(row.metrics, ip)
    {
        const fieldMetrics& m = row.metrics[ip];

        os  << ' ' << m.integral
            << ' ' << m.integral - integral0_[ip]
            << ' ' << m.absIntegral
            << ' ' << m.minimum
            << ' ' << m.maximum
            << ' ' << m.variance
            << ' ' << m.L1Drift
            << ' ' << m.L2Drift
            << ' ' << m.LinfDrift
            << ' ' << m.L1Error
            << ' ' << m.L2Error
            << ' ' << m.LinfError;
    }

    forAll(row.productIntegrals, ip)
    {
        os  << ' ' << row.productIntegrals[ip]
            << ' ' << row.productIntegrals[ip] - productIntegral0_[ip];
    }

    os  << endl;
}


} // End namespace cyclicRemap
} // End namespace Foam


// ************************************************************************* //
