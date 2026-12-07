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
    Foam::cyclicRemap::compensatedSum

Description
    Neumaier-compensated sum: s + x, the low part lost by each addition
    accumulated in c, s + c returned.  A plain sum of many terms of one sign
    loses digits that the drift columns of the table measure, so every global
    sum of the tool is compensated.  Terms are added in cell order; global()
    combines the per-rank results by the same compensated sum in rank order,
    so the result does not depend on the order in which ranks finish.  The
    extremes (the minimum, the maximum and the largest differences) are not
    sums: they are loops reduced with minOp and maxOp.

    The global sums built on it, totalVolume() (the sum of the cell volumes)
    and the two volumeIntegral() overloads (the volume-weighted integrals),
    are compensated sums too.  The bits of every table column depend on this
    summation order, which must not change.

SourceFiles
    compensatedSum.C

\*---------------------------------------------------------------------------*/

#ifndef compensatedSum_H
#define compensatedSum_H

#include "scalarField.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace cyclicRemap
{

/*---------------------------------------------------------------------------*\
                       Class compensatedSum Declaration
\*---------------------------------------------------------------------------*/

class compensatedSum
{
    // Private Data

        //- The running sum
        scalar s_;

        //- The accumulated low part lost by the additions
        scalar c_;


public:

    // Constructors

        //- Construct a zero sum
        compensatedSum()
        :
            s_(0),
            c_(0)
        {}


    // Member Functions

        //- Add a term
        void add(const scalar x)
        {
            const scalar t = s_ + x;

            if (mag(s_) >= mag(x))
            {
                c_ += (s_ - t) + x;
            }
            else
            {
                c_ += (x - t) + s_;
            }

            s_ = t;
        }

        //- Return the sum of this rank's terms
        scalar local() const
        {
            return s_ + c_;
        }

        //- Gather the per-rank values into a list of nProcs scalars, combine
        //  them in rank order on the master and broadcast the result.
        //  Collective: every rank calls it, outside any master-only branch
        scalar global() const;
};


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

//- Compensated global sum of the cell volumes: gSum(V)
scalar totalVolume(const scalarField& V);

//- Compensated global sum gSum(V*f)
scalar volumeIntegral(const scalarField& V, const scalarField& f);

//- Compensated global sum gSum(V*a*b)
scalar volumeIntegral
(
    const scalarField& V,
    const scalarField& a,
    const scalarField& b
);


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace cyclicRemap
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
