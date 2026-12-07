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

#include "remapSpecification.H"
#include "checkKeywords.H"
#include "ListOps.H"
#include "OSspecific.H"
#include "PstreamReduceOps.H"

namespace Foam
{
namespace cyclicRemap
{

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

const NamedEnum<remapSpecification::engineType, 2>
remapSpecification::engineTypeNames_
{
    "intersection",
    "nearest"
};


const NamedEnum<remapSpecification::initialisationType, 2>
remapSpecification::initialisationTypeNames_
{
    "cellAverage",
    "pointSample"
};


const NamedEnum<remapSpecification::boundaryValuesType, 2>
remapSpecification::boundaryValuesTypeNames_
{
    "zeroGradient",
    "faceAverage"
};


const scalar remapSpecification::defaultCoverageTolerance_ = 1e-9;

const scalar remapSpecification::maxCoverageTolerance_ = 1e-3;


// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

remapSpecification::remapSpecification
(
    const dictionary& dict,
    const fileName& globalPath
)
:
    runName_(),
    meshA_(),
    meshB_(),
    engine_(engineType::intersection),
    initialisation_(initialisationType::cellAverage),
    nCycles_(0),
    writeCycles_(),
    coverageTolerance_(defaultCoverageTolerance_),
    quadratureLevel_(-1),
    boundaryValues_(boundaryValuesType::zeroGradient),
    profiles_(),
    products_()
{
    checkKeywords
    (
        dict,
        wordList
        ({
            "runName", "meshA", "meshB", "engine", "coverageTolerance",
            "nCycles", "writeCycles", "initialisation", "quadratureLevel",
            "boundaryValues", "profiles", "products"
        }),
        "cyclicRemapDict (" + dict.name() + ")"
    );

    runName_ = dict.lookup<word>("runName");

    if (runName_.empty())
    {
        FatalIOErrorInFunction(dict)
            << "runName is empty"
            << exit(FatalIOError);
    }

    {
        const fileName dir
        (
            globalPath/"postProcessing"/"cyclicRemap"/runName_
        );

        label exists = Pstream::master() && isDir(dir) ? 1 : 0;
        reduce(exists, sumOp());

        if (exists)
        {
            FatalIOErrorInFunction(dict)
                << "runName '" << runName_ << "' already exists: " << dir
                << ". A run never overwrites another; choose a new runName"
                << exit(FatalIOError);
        }
    }

    meshA_ = dict.lookup<word>("meshA");
    meshB_ = dict.lookup<word>("meshB");

    if (meshA_ == meshB_)
    {
        FatalIOErrorInFunction(dict)
            << "meshA and meshB are the same region '" << meshA_
            << "': they must be distinct"
            << exit(FatalIOError);
    }

    const word engineWord(dict.lookup<word>("engine"));

    if (engineWord == "matching")
    {
        FatalIOErrorInFunction(dict)
            << "engine 'matching' is not supported: it couples identical "
            << "meshes only (a cycle is then the identity by construction), "
            << "and on any other pair it silently couples almost nothing. "
            << "Supported engines: intersection nearest"
            << exit(FatalIOError);
    }

    const FixedList<word, 2>& engineNames = engineTypeNames_;

    if (findIndex(engineNames, engineWord) == -1)
    {
        FatalIOErrorInFunction(dict)
            << "Unknown engine '" << engineWord
            << "'. Supported engines: intersection nearest"
            << exit(FatalIOError);
    }

    engine_ = engineTypeNames_[engineWord];

    if (dict.found("coverageTolerance"))
    {
        if (!intersection())
        {
            FatalIOErrorInFunction(dict)
                << "coverageTolerance is rejected under engine "
                << engineName()
                << ": coverage is checked for intersection only"
                << exit(FatalIOError);
        }

        coverageTolerance_ = dict.lookup<scalar>("coverageTolerance");

        if
        (
            !(
                coverageTolerance_ > 0
             && coverageTolerance_ <= maxCoverageTolerance_
            )
        )
        {
            FatalIOErrorInFunction(dict)
                << "coverageTolerance " << coverageTolerance_
                << " is outside (0, " << maxCoverageTolerance_ << "]"
                << exit(FatalIOError);
        }
    }

    nCycles_ = dict.lookup<label>("nCycles");

    if (nCycles_ < 1)
    {
        FatalIOErrorInFunction(dict)
            << "nCycles " << nCycles_ << " must be >= 1"
            << exit(FatalIOError);
    }

    writeCycles_ = dict.lookup<labelList>("writeCycles");

    forAll(writeCycles_, i)
    {
        if (writeCycles_[i] < 0 || writeCycles_[i] > nCycles_)
        {
            FatalIOErrorInFunction(dict)
                << "writeCycles entry " << writeCycles_[i]
                << " is outside [0, nCycles = " << nCycles_ << "]"
                << exit(FatalIOError);
        }

        if (i > 0 && writeCycles_[i] <= writeCycles_[i - 1])
        {
            FatalIOErrorInFunction(dict)
                << "writeCycles " << writeCycles_
                << " is not strictly increasing"
                << exit(FatalIOError);
        }
    }

    const word initialisationWord(dict.lookup<word>("initialisation"));

    const FixedList<word, 2>& initialisationNames =
        initialisationTypeNames_;

    if (findIndex(initialisationNames, initialisationWord) == -1)
    {
        FatalIOErrorInFunction(dict)
            << "Unknown initialisation '" << initialisationWord
            << "'. Valid: cellAverage pointSample"
            << exit(FatalIOError);
    }

    initialisation_ = initialisationTypeNames_[initialisationWord];

    if (cellAverage())
    {
        quadratureLevel_ = dict.lookup<label>("quadratureLevel");

        if (quadratureLevel_ < 0)
        {
            FatalIOErrorInFunction(dict)
                << "quadratureLevel " << quadratureLevel_ << " must be >= 0"
                << exit(FatalIOError);
        }
    }
    else if (dict.found("quadratureLevel"))
    {
        FatalIOErrorInFunction(dict)
            << "quadratureLevel is not allowed with initialisation "
            << "pointSample: a point sample has no quadrature"
            << exit(FatalIOError);
    }

    // The default is the cell value on every patch (zeroGradient)
    word boundaryValuesWord
    (
        boundaryValuesTypeNames_[boundaryValuesType::zeroGradient]
    );

    if (dict.found("boundaryValues"))
    {
        boundaryValuesWord = dict.lookup<word>("boundaryValues");
    }

    const FixedList<word, 2>& boundaryValuesNames =
        boundaryValuesTypeNames_;

    if (findIndex(boundaryValuesNames, boundaryValuesWord) == -1)
    {
        FatalIOErrorInFunction(dict)
            << "Unknown boundaryValues '" << boundaryValuesWord
            << "'. Valid: zeroGradient faceAverage"
            << exit(FatalIOError);
    }

    boundaryValues_ = boundaryValuesTypeNames_[boundaryValuesWord];

    if (faceAverage() && !cellAverage())
    {
        FatalIOErrorInFunction(dict)
            << "boundaryValues faceAverage requires initialisation "
            << "cellAverage: a point sample has no quadrature"
            << exit(FatalIOError);
    }

    const dictionary& profileDicts = dict.subDict("profiles");
    const wordList names(profileDicts.toc());

    if (names.empty())
    {
        FatalIOErrorInFunction(dict)
            << "profiles has no entry: at least one is required"
            << exit(FatalIOError);
    }

    profiles_.setSize(names.size());

    forAll(names, i)
    {
        if (!profileDicts.isDict(names[i]))
        {
            FatalIOErrorInFunction(profileDicts)
                << "profiles entry '" << names[i] << "' is not a dictionary"
                << exit(FatalIOError);
        }

        profiles_.set
        (
            i,
            profile::New(names[i], profileDicts.subDict(names[i]))
        );
    }

    const List<wordList> products(dict.lookup<List<wordList>>("products"));
    products_.setSize(products.size());

    forAll(products, i)
    {
        if (products[i].size() != 2)
        {
            FatalIOErrorInFunction(dict)
                << "products entry " << products[i] << " is not a pair of "
                << "profile names"
                << exit(FatalIOError);
        }

        labelPair pair(-1, -1);

        forAll(profiles_, profilei)
        {
            if (profiles_[profilei].name() == products[i][0])
            {
                pair.first() = profilei;
            }

            if (profiles_[profilei].name() == products[i][1])
            {
                pair.second() = profilei;
            }
        }

        if (pair.first() < 0 || pair.second() < 0)
        {
            FatalIOErrorInFunction(dict)
                << "products entry " << products[i] << " names a profile "
                << "that is not in profiles " << names
                << exit(FatalIOError);
        }

        products_[i] = pair;
    }
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

bool remapSpecification::writeCycle(const label cycle) const
{
    return findIndex(writeCycles_, cycle) != -1;
}


} // End namespace cyclicRemap
} // End namespace Foam


// ************************************************************************* //
