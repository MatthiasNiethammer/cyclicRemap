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

#include "remapMaps.H"
#include "volFields.H"
#include "PstreamReduceOps.H"

#include <cmath>

namespace Foam
{
namespace cyclicRemap
{

// * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * * //

coverageStatistics checkCoverage
(
    const fvMeshToFvMesh& map,
    const meshData& src,
    const meshData& tgt,
    const word& mapName,
    const scalar tolerance
)
{
    tmp<volScalarField::Internal> tone
    (
        volScalarField::Internal::New
        (
            "one",
            src.mesh(),
            dimensionedScalar(dimless, 1)
        )
    );
    tmp<volScalarField::Internal> tzero
    (
        volScalarField::Internal::New
        (
            "zero",
            tgt.mesh(),
            dimensionedScalar(dimless, 0)
        )
    );

    tmp<volScalarField::Internal> tcov(map.srcToTgt<scalar>(tone(), tzero()));
    const scalarField& cov = tcov().primitiveField();

    coverageStatistics statistics;
    statistics.min = great;
    statistics.max = -great;
    statistics.nBeyond = 0;

    forAll(cov, i)
    {
        statistics.min = min(statistics.min, cov[i]);
        statistics.max = max(statistics.max, cov[i]);

        if (!(mag(cov[i] - 1) <= tolerance))
        {
            ++statistics.nBeyond;
        }
    }

    reduce(statistics.min, minOp());
    reduce(statistics.max, maxOp());
    reduce(statistics.nBeyond, sumOp());

    if (statistics.nBeyond)
    {
        FatalErrorInFunction
            << "Coverage of mesh " << tgt.name() << " by " << src.name()
            << " (mapper " << mapName << ") is outside 1 +/- " << tolerance
            << ": min " << statistics.min << ", max " << statistics.max
            << ", " << statistics.nBeyond
            << " cell(s) beyond the tolerance"
            << exit(FatalError);
    }

    return statistics;
}


void checkFinite
(
    const word& profileName,
    const word& mapName,
    const word& meshName,
    const label cycle,
    const scalarField& f
)
{
    label nBad = 0;

    forAll(f, i)
    {
        if (!std::isfinite(f[i]))
        {
            ++nBad;
        }
    }

    reduce(nBad, sumOp());

    if (nBad)
    {
        FatalErrorInFunction
            << "Non-finite value in profile '" << profileName
            << "' after map " << mapName << " in cycle " << cycle
            << " on mesh " << meshName << ": " << nBad << " cell(s)"
            << exit(FatalError);
    }
}


void mapProfiles
(
    const fvMeshToFvMesh& map,
    const meshData& src,
    const meshData& tgt,
    const word& mapName,
    const label cycle,
    const remapSpecification& spec,
    const List<scalarField>& srcFields,
    List<scalarField>& tgtFields
)
{
    forAll(spec.profiles(), ip)
    {
        const word& name = spec.profiles()[ip].name();

        tmp<volScalarField::Internal> tsrc
        (
            volScalarField::Internal::New
            (
                "map." + name,
                src.mesh(),
                dimless,
                srcFields[ip]
            )
        );

        tmp<volScalarField::Internal> ttgt(map.srcToTgt<scalar>(tsrc()));
        tgtFields[ip] = ttgt().primitiveField();

        checkFinite(name, mapName, tgt.name(), cycle, tgtFields[ip]);
    }
}


label countNonDeterministic
(
    const fvMeshToFvMesh& mapAB,
    const meshData& mdA,
    const meshData& mdB,
    const remapSpecification& spec,
    const List<scalarField>& u0
)
{
    const fvMeshToFvMesh mapAB2(mdA.mesh(), mdB.mesh(), spec.engineName());

    label nNonDeterministic = 0;

    forAll(spec.profiles(), ip)
    {
        tmp<volScalarField::Internal> tfield
        (
            volScalarField::Internal::New
            (
                "u0." + spec.profiles()[ip].name(),
                mdA.mesh(),
                dimless,
                u0[ip]
            )
        );
        tmp<volScalarField::Internal> tmapped1
        (
            mapAB.srcToTgt<scalar>(tfield())
        );
        tmp<volScalarField::Internal> tmapped2
        (
            mapAB2.srcToTgt<scalar>(tfield())
        );

        const scalarField& mapped1 = tmapped1().primitiveField();
        const scalarField& mapped2 = tmapped2().primitiveField();

        forAll(mapped1, i)
        {
            // a NaN from either mapper is not "identical"; the finite check
            // stops the cycle that follows
            if (!(mapped1[i] == mapped2[i]))
            {
                ++nNonDeterministic;
            }
        }
    }

    reduce(nNonDeterministic, sumOp());

    return nNonDeterministic;
}


} // End namespace cyclicRemap
} // End namespace Foam


// ************************************************************************* //
