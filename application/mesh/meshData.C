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

#include "meshData.H"
#include "volFields.H"
#include "cellAverages.H"
#include "compensatedSum.H"
#include "tetOverlapVolume.H"
#include "PstreamReduceOps.H"

namespace Foam
{
namespace cyclicRemap
{

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

meshData::meshData(const fvMesh& mesh, const word& name)
:
    mesh_(mesh),
    name_(name),
    V_(mesh.V().primitiveField()),
    Vtotal_(totalVolume(V_)),
    nCells_(returnReduce(mesh.nCells(), sumOp())),
    exactAverage_(),
    volumeDefect_(0),
    quadratureVolumeDefect_(0),
    linearCentroidDefect_(0),
    quadraturePoints_(0),
    quadratureDefect_()
{}


// * * * * * * * * * * * * * Private Member Functions  * * * * * * * * * * * //

scalar meshData::gMaxMagDiff
(
    const scalarField& a,
    const scalarField& b
)
{
    scalar maxDiff = 0;

    forAll(a, i)
    {
        maxDiff = max(maxDiff, mag(a[i] - b[i]));
    }

    reduce(maxDiff, maxOp());

    return maxDiff;
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

void meshData::initialise(const remapSpecification& spec)
{
    const vectorField& C = mesh_.C();
    const UPtrList<const profile> profiles(constProfiles(spec.profiles()));
    const label nProfiles = profiles.size();

    // Volume consistency: max|Vtilde/V - 1|, Vtilde from
    // tetOverlapVolume::cellVolumeMinDecomp
    {
        tetOverlapVolume tov;
        scalar defect = 0;

        forAll(V_, celli)
        {
            const scalar Vtilde = tov.cellVolumeMinDecomp(mesh_, celli);
            defect = max(defect, mag(Vtilde/V_[celli] - 1));
        }

        reduce(defect, maxOp());

        volumeDefect_ = defect;
    }

    exactAverage_.setSize(nProfiles);

    if (!spec.cellAverage())
    {
        forAll(profiles, ip)
        {
            exactAverage_[ip].setSize(mesh_.nCells());
            forAll(C, celli)
            {
                exactAverage_[ip][celli] =
                    profiles[ip].value(C[celli]);
            }
        }

        return;
    }

    // The profiles, then the linear probe 1 + 2x + 3y of quadrature check 2
    const linearProfile probe("probe", 1, Zero, vector(2, 3, 0));

    UPtrList<const profile> probed(nProfiles + 1);
    forAll(profiles, ip)
    {
        probed.set(ip, &profiles[ip]);
    }
    probed.set(nProfiles, &probe);

    const cellAverages averages(mesh_, spec.quadratureLevel(), probed);

    quadraturePoints_ = averages.nPointsMax();

    // Quadrature check 1: the weights sum to V
    {
        scalar defect = 0;
        forAll(averages.sumW(), celli)
        {
            defect =
                max(defect, mag(averages.sumW()[celli]/V_[celli] - 1));
        }
        reduce(defect, maxOp());
        quadratureVolumeDefect_ = defect;
    }

    // Quadrature check 2: the linear average equals u(C), relative to the
    // cell's largest sampled value
    {
        scalar defect = 0;
        forAll(C, celli)
        {
            defect =
                max
                (
                    defect,
                    mag
                    (
                        averages.average()[nProfiles][celli]
                      - probe.value(C[celli])
                    )
                   /averages.maxAbs()[nProfiles][celli]
                );
        }
        reduce(defect, maxOp());
        linearCentroidDefect_ = defect;
    }

    forAll(profiles, ip)
    {
        exactAverage_[ip] = averages.average()[ip];
    }

    // Quadrature check 3: the quadrature defect, level L against level L + 1
    {
        const cellAverages finer(mesh_, spec.quadratureLevel() + 1, profiles);

        quadratureDefect_.setSize(nProfiles);
        forAll(profiles, ip)
        {
            quadratureDefect_[ip] =
                gMaxMagDiff(exactAverage_[ip], finer.average()[ip]);
        }
    }
}


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

autoPtr<fvMesh> readMesh
(
    const Time& runTime,
    const word& regionName
)
{
    autoPtr<fvMesh> meshPtr
    (
        new fvMesh
        (
            IOobject(regionName, runTime.name(), runTime),
            false
        )
    );

    meshPtr().postConstruct(false, false, fvMesh::stitchType::nonGeometric);

    return meshPtr;
}


} // End namespace cyclicRemap
} // End namespace Foam


// ************************************************************************* //
