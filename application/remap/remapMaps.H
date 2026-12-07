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

InNamespace
    Foam::cyclicRemap

Description
    The maps of the cyclic-remap tool: the coverage pre-flight of a mapper,
    one map of every profile with a finite check after it, and the
    determinism check of two mappers.

    Each map is fvMeshToFvMesh::srcToTgt of a VolInternalField, in the
    overload that takes no left-over field.  Every function is collective.

SourceFiles
    remapMaps.C

\*---------------------------------------------------------------------------*/

#ifndef remapMaps_H
#define remapMaps_H

#include "fvMeshToFvMesh.H"
#include "meshData.H"
#include "remapSpecification.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace cyclicRemap
{

/*---------------------------------------------------------------------------*\
                      Class coverageStatistics Declaration
\*---------------------------------------------------------------------------*/

//- The coverage of the target mesh by the source mesh of a mapper
struct coverageStatistics
{
    //- The smallest and largest coverage of a target cell
    scalar min;
    scalar max;

    //- The number of target cells whose coverage is not 1 within the
    //  tolerance
    label nBeyond;
};


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

//- Return the coverage of the target by the source, through the left-over
//  overload: srcToTgt(one on the source, zero on the target) returns, per
//  target cell, the sum of its intersection weights over the cell volume,
//  which is 1 where the source covers the cell completely.  Fatal if the
//  coverage of a target cell differs from 1 by more than the tolerance;
//  mapName ("A->B") names the mapper in the message
coverageStatistics checkCoverage
(
    const fvMeshToFvMesh& map,
    const meshData& src,
    const meshData& tgt,
    const word& mapName,
    const scalar tolerance
);

//- Check that no value of the field is non-finite on any rank, else
//  FatalError naming the profile, the map, the cycle and the mesh
void checkFinite
(
    const word& profileName,
    const word& mapName,
    const word& meshName,
    const label cycle,
    const scalarField& f
);

//- Map every profile field from the source to the target mesh and check
//  that the result is finite.  One half of a cycle: v^k = P_AB u^(k-1) on B,
//  or u^k = P_BA v^k on A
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
);

//- Return the number of values on which a second (A,B) mapper, built as the
//  first was, maps u^0 differently from mapAB.  A NaN from either mapper is
//  not "identical"; the finite check stops the cycle that follows
label countNonDeterministic
(
    const fvMeshToFvMesh& mapAB,
    const meshData& mdA,
    const meshData& mdB,
    const remapSpecification& spec,
    const List<scalarField>& u0
);


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace cyclicRemap
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
