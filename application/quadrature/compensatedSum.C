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

#include "compensatedSum.H"
#include "PstreamReduceOps.H"

namespace Foam
{
namespace cyclicRemap
{

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

scalar compensatedSum::global() const
{
    List<scalar> parts(Pstream::nProcs(), scalar(0));
    parts[Pstream::myProcNo()] = local();
    Pstream::gatherList(parts);

    scalar result = 0;

    if (Pstream::master())
    {
        compensatedSum total;

        forAll(parts, proci)
        {
            total.add(parts[proci]);
        }

        result = total.local();
    }

    Pstream::scatter(result);

    return result;
}


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

scalar totalVolume(const scalarField& V)
{
    compensatedSum sum;

    forAll(V, i)
    {
        sum.add(V[i]);
    }

    return sum.global();
}


scalar volumeIntegral
(
    const scalarField& V,
    const scalarField& f
)
{
    compensatedSum sum;

    forAll(f, i)
    {
        sum.add(V[i]*f[i]);
    }

    return sum.global();
}


scalar volumeIntegral
(
    const scalarField& V,
    const scalarField& a,
    const scalarField& b
)
{
    compensatedSum sum;

    forAll(a, i)
    {
        sum.add(V[i]*a[i]*b[i]);
    }

    return sum.global();
}


} // End namespace cyclicRemap
} // End namespace Foam


// ************************************************************************* //
