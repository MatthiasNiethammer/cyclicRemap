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

Class
    Foam::cyclicRemap::meshData

Description
    One of the two meshes of a cyclic-remap run: its cell volumes, its exact
    profile averages (the reference every error is measured against) and the
    consistency measures of the table header: the volume consistency of the
    cells and the accuracy of the quadrature.

    Construction is in two steps, so that the coverage check of the mappers
    runs before the quadrature, which is the expensive part: meshData() reads
    the volumes and counts the cells, initialise() fills the rest.  Both are
    collective.

SourceFiles
    meshData.C

\*---------------------------------------------------------------------------*/

#ifndef meshData_H
#define meshData_H

#include "fvMesh.H"
#include "remapSpecification.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace cyclicRemap
{

/*---------------------------------------------------------------------------*\
                          Class meshData Declaration
\*---------------------------------------------------------------------------*/

class meshData
{
    // Private Data

        //- The mesh
        const fvMesh& mesh_;

        //- The name of the region
        const word name_;

        //- The cell volumes
        scalarField V_;

        //- The total volume, gSum(V)
        scalar Vtotal_;

        //- The number of cells over all ranks
        label nCells_;

        //- Per profile, the exact cell averages: the point values at the
        //  cell centres under pointSample, the quadrature averages under
        //  cellAverage
        List<scalarField> exactAverage_;

        //- Volume consistency: max|Vtilde/V - 1|, Vtilde from
        //  tetOverlapVolume::cellVolumeMinDecomp, the cell volume the mapper
        //  works with
        scalar volumeDefect_;

        //- Quadrature check 1: max|sum of the quadrature weights/V - 1|
        scalar quadratureVolumeDefect_;

        //- Quadrature check 2: the largest difference between the quadrature
        //  average of the linear probe 1 + 2x + 3y and its value at the cell
        //  centre, relative to the cell's largest sampled value
        scalar linearCentroidDefect_;

        //- The largest number of quadrature points of any cell
        label quadraturePoints_;

        //- Quadrature check 3: per profile, the largest difference between
        //  the quadrature average at level L and at level L + 1
        scalarField quadratureDefect_;


    // Private Member Functions

        //- Return the largest |a - b| over all ranks
        static scalar gMaxMagDiff(const scalarField& a, const scalarField& b);


public:

    // Constructors

        //- Construct from the mesh and the name of its region
        meshData(const fvMesh& mesh, const word& name);

        //- Disallow default bitwise copy construction
        meshData(const meshData&) = delete;


    // Member Functions

        // Access

            const fvMesh& mesh() const
            {
                return mesh_;
            }

            const word& name() const
            {
                return name_;
            }

            //- The cell volumes
            const scalarField& V() const
            {
                return V_;
            }

            //- The total volume
            scalar Vtotal() const
            {
                return Vtotal_;
            }

            label nCells() const
            {
                return nCells_;
            }

            const List<scalarField>& exactAverage() const
            {
                return exactAverage_;
            }

            scalar volumeDefect() const
            {
                return volumeDefect_;
            }

            scalar quadratureVolumeDefect() const
            {
                return quadratureVolumeDefect_;
            }

            scalar linearCentroidDefect() const
            {
                return linearCentroidDefect_;
            }

            label quadraturePoints() const
            {
                return quadraturePoints_;
            }

            const scalarField& quadratureDefect() const
            {
                return quadratureDefect_;
            }

        // Edit

            //- Initialise every profile on the mesh and measure the volume
            //  consistency and the quadrature checks.  Collective
            void initialise(const remapSpecification&);


    // Member Operators

        //- Disallow default bitwise assignment
        void operator=(const meshData&) = delete;
};


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

//- Read the mesh of a region as mapFieldsPar constructs two: two regions of
//  one case
autoPtr<fvMesh> readMesh(const Time& runTime, const word& regionName);


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace cyclicRemap
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
