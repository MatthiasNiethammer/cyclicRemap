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
    Foam::cyclicRemap::quadratureAccumulator
    Foam::cyclicRemap::cellAverages

Description
    The quadrature of the cyclic-remap tool: the accumulator of the weights
    and the weighted profile values over one tetrahedron or triangle,
    subdivided by midpoints, and the cell and boundary-face averages of every
    profile built on it.

    The recursion order of the subdivision and the summation order fix the
    bits of the result, so the tool reproduces its numbers exactly from run
    to run; they must not change.

SourceFiles
    cellAverages.C

\*---------------------------------------------------------------------------*/

#ifndef cellAverages_H
#define cellAverages_H

#include "fvMesh.H"
#include "profiles.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace cyclicRemap
{

/*---------------------------------------------------------------------------*\
                   Class quadratureAccumulator Declaration
\*---------------------------------------------------------------------------*/

class quadratureAccumulator
{
    // Private Data

        //- The 4-point tetrahedron rule: the barycentric points are the
        //  permutations of (a, b, b, b), the weights equal, V/4
        static const scalar tetRuleA_;
        static const scalar tetRuleB_;

        //- The profiles integrated
        const UPtrList<const profile>& profiles_;

        //- The sum of the weights
        scalar sumW_;

        //- The sums of the weight times the profile value, per profile
        scalarField sumWU_;

        //- The largest magnitude of the profile value sampled, per profile
        scalarField maxAbsU_;

        //- The number of quadrature points
        label nPoints_;


public:

    // Constructors

        //- Construct for the profiles, which must outlive the accumulator
        quadratureAccumulator(const UPtrList<const profile>& profiles);


    // Member Functions

        // Access

            scalar sumW() const
            {
                return sumW_;
            }

            //- Per profile, the sum of the weight times the profile value
            const scalarField& sumWU() const
            {
                return sumWU_;
            }

            //- Per profile, the largest magnitude sampled (tetrahedra only)
            const scalarField& maxAbsU() const
            {
                return maxAbsU_;
            }

            label nPoints() const
            {
                return nPoints_;
            }

        // Edit

            //- Zero the sums
            void reset();

            //- Add one tetrahedron, subdivided level times by midpoint
            //  subdivision into 8 sub-tets (the 4 corners, and the octahedron
            //  split along the diagonal m01-m23, ringed by m02 m12 m13 m03),
            //  each integrated by the 4-point rule
            void addTet
            (
                const point& a,
                const point& b,
                const point& c,
                const point& d,
                const label level
            );

            //- Add one triangle, subdivided level times by midpoint
            //  subdivision into 4, each sub-triangle integrated by the
            //  3-point edge-midpoint rule with weights A/3 (exact to degree
            //  2)
            void addTri
            (
                const point& a,
                const point& b,
                const point& c,
                const label level
            );
};


/*---------------------------------------------------------------------------*\
                         Class cellAverages Declaration
\*---------------------------------------------------------------------------*/

//- Cell averages of every profile: the cell is decomposed into tetrahedra
//  with the apex mesh.C()[c], one per triangle (face centre, e0, e1) of every
//  edge of every face of the cell
class cellAverages
{
    // Private Data

        //- Per profile, the average over each cell
        List<scalarField> average_;

        //- Per profile, the largest magnitude sampled in each cell
        List<scalarField> maxAbs_;

        //- The sum of the quadrature weights of each cell
        scalarField sumW_;

        //- The largest number of quadrature points of any cell, over all
        //  ranks
        label nPointsMax_;


public:

    // Constructors

        //- Construct by quadrature over the cells of the mesh.  Collective:
        //  the point count is reduced
        cellAverages
        (
            const fvMesh& mesh,
            const label level,
            const UPtrList<const profile>& profiles
        );


    // Member Functions

        const List<scalarField>& average() const
        {
            return average_;
        }

        const List<scalarField>& maxAbs() const
        {
            return maxAbs_;
        }

        const scalarField& sumW() const
        {
            return sumW_;
        }

        label nPointsMax() const
        {
            return nPointsMax_;
        }
};


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

//- Face averages of every profile on every boundary face of the mesh
//  by the triangles (face centre, e0, e1), one per edge of the face.  The
//  result is indexed [profile][patch] and each entry is a patch-sized field
List<List<scalarField>> boundaryFaceAverages
(
    const fvMesh& mesh,
    const label level,
    const UPtrList<const profile>& profiles
);


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace cyclicRemap
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
