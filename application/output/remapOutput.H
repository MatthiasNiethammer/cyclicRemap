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
    The fields the cyclic-remap tool writes at the chosen cycles: the
    geometry of both meshes at cycle 0 and the profile fields of the cycle,
    named <profile>.<runName>, as volScalarFields in the time directory of
    the cycle.

    Every field declares its patch types and is written whole, interior and
    boundary: the patches that are not evaluated by the field's own type are
    assigned, and the field is evaluated once after the write that completes
    it, so that a processor patch holds its neighbour's values.

SourceFiles
    remapOutput.C

\*---------------------------------------------------------------------------*/

#ifndef remapOutput_H
#define remapOutput_H

#include "Time.H"
#include "meshData.H"
#include "remapSpecification.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace cyclicRemap
{

//- Write the cell centres cellC and the cell volumes cellV of the mesh
void writeGeometry(const Time& runTime, const fvMesh& mesh);

//- Write the cell values as a volScalarField with zeroGradient patches
void writeCellField
(
    const Time& runTime,
    const fvMesh& mesh,
    const word& name,
    const scalarField& values
);

//- The cycle-0 field for boundaryValues faceAverage: every non-constraint
//  patch is calculated and holds the face averages.  A constraint patch
//  (processor, cyclic, empty, symmetry, wedge) keeps its own type whatever
//  type is asked for, and is evaluated once afterwards
void writeFaceAverageField
(
    const Time& runTime,
    const fvMesh& mesh,
    const word& name,
    const scalarField& values,
    const List<scalarField>& patchValues
);

//- Write the fields of cycle cycle if the specification asks for it: u on
//  mesh A, and from cycle 1 on v on mesh B.  Cycle 0 also writes the
//  geometry, and the face averages of the profile on the patches of A if
//  the specification says so.  Sets the time of the run to the cycle
void writeCycle
(
    Time& runTime,
    const remapSpecification& spec,
    const meshData& mdA,
    const meshData& mdB,
    const label cycle,
    const List<scalarField>& u,
    const List<scalarField>& v,
    const List<List<scalarField>>& faceAverages
);


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace cyclicRemap
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
