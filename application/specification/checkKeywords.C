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

#include "checkKeywords.H"
#include "ListOps.H"

namespace Foam
{
namespace cyclicRemap
{

// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

void checkKeywords
(
    const dictionary& dict,
    const wordList& known,
    const string& where
)
{
    const wordList toc(dict.toc());

    forAll(toc, i)
    {
        if (findIndex(known, toc[i]) == -1)
        {
            FatalIOErrorInFunction(dict)
                << "Unknown keyword '" << toc[i] << "' in " << where
                << ". Known keywords: " << known
                << exit(FatalIOError);
        }
    }
}


} // End namespace cyclicRemap
} // End namespace Foam


// ************************************************************************* //
