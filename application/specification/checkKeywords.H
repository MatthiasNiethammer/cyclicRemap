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
    The unknown-keyword check of the cyclic-remap tool: a misspelt keyword
    must stop the run, not be silently ignored while a default is used.

    OpenFOAM-dev provides no mechanism that rejects an unknown keyword
    (fvModel::keywords has no consumer, and optionalSubDict returns the parent
    dictionary when the sub-dictionary is absent), so the known set is
    subtracted from the dictionary's table of contents here.

SourceFiles
    checkKeywords.C

\*---------------------------------------------------------------------------*/

#ifndef checkKeywords_H
#define checkKeywords_H

#include "dictionary.H"
#include "wordList.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace cyclicRemap
{

//- Fail with a FatalIOError naming the first keyword of dict that is not in
//  known, and the known keywords; where names the dictionary in the message
void checkKeywords
(
    const dictionary& dict,
    const wordList& known,
    const string& where
);


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace cyclicRemap
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
