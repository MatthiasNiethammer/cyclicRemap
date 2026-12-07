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

#include "remapOutput.H"
#include "volFields.H"
#include "calculatedFvPatchField.H"

namespace Foam
{
namespace cyclicRemap
{

// * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * * //

void writeGeometry(const Time& runTime, const fvMesh& mesh)
{
    {
        volVectorField f
        (
            IOobject
            (
                "cellC",
                runTime.name(),
                mesh,
                IOobject::NO_READ,
                IOobject::NO_WRITE
            ),
            mesh,
            dimensionedVector(dimLength, Zero),
            wordList(mesh.boundary().size(), "zeroGradient")
        );

        f.primitiveFieldRef() = mesh.C().primitiveField();
        f.correctBoundaryConditions();
        f.write();
    }

    {
        volScalarField f
        (
            IOobject
            (
                "cellV",
                runTime.name(),
                mesh,
                IOobject::NO_READ,
                IOobject::NO_WRITE
            ),
            mesh,
            dimensionedScalar(dimVolume, 0),
            wordList(mesh.boundary().size(), "zeroGradient")
        );

        f.primitiveFieldRef() = mesh.V().primitiveField();
        f.correctBoundaryConditions();
        f.write();
    }
}


void writeCellField
(
    const Time& runTime,
    const fvMesh& mesh,
    const word& name,
    const scalarField& values
)
{
    volScalarField f
    (
        IOobject
        (
            name,
            runTime.name(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionedScalar(dimless, 0),
        wordList(mesh.boundary().size(), "zeroGradient")
    );

    f.primitiveFieldRef() = values;
    f.correctBoundaryConditions();
    f.write();
}


void writeFaceAverageField
(
    const Time& runTime,
    const fvMesh& mesh,
    const word& name,
    const scalarField& values,
    const List<scalarField>& patchValues
)
{
    volScalarField f
    (
        IOobject
        (
            name,
            runTime.name(),
            mesh,
            IOobject::NO_READ,
            IOobject::NO_WRITE
        ),
        mesh,
        dimensionedScalar(dimless, 0),
        wordList(mesh.boundary().size(), "calculated")
    );

    f.primitiveFieldRef() = values;

    volScalarField::Boundary& bf = f.boundaryFieldRef();

    forAll(bf, patchi)
    {
        if (bf[patchi].type() == calculatedFvPatchField<scalar>::typeName)
        {
            bf[patchi] == patchValues[patchi];
        }
    }

    f.correctBoundaryConditions();
    f.write();
}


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
)
{
    if (!spec.writeCycle(cycle))
    {
        return;
    }

    runTime.setTime(scalar(cycle), cycle);

    if (cycle == 0)
    {
        writeGeometry(runTime, mdA.mesh());
        writeGeometry(runTime, mdB.mesh());
    }

    forAll(spec.profiles(), ip)
    {
        const word fieldName(spec.profiles()[ip].name() + "." + spec.runName());

        if (cycle == 0 && spec.faceAverage())
        {
            writeFaceAverageField
            (
                runTime,
                mdA.mesh(),
                fieldName,
                u[ip],
                faceAverages[ip]
            );
        }
        else
        {
            writeCellField(runTime, mdA.mesh(), fieldName, u[ip]);
        }

        if (cycle > 0)
        {
            writeCellField(runTime, mdB.mesh(), fieldName, v[ip]);
        }
    }
}


} // End namespace cyclicRemap
} // End namespace Foam


// ************************************************************************* //
