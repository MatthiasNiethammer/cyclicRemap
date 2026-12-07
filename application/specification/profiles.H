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
    Foam::cyclicRemap::profile
    Foam::cyclicRemap::constantProfile
    Foam::cyclicRemap::linearProfile
    Foam::cyclicRemap::radialProfile
    Foam::cyclicRemap::cosineHillProfile
    Foam::cyclicRemap::discProfile

Description
    The analytic scalar profiles of the cyclic-remap tool: constant, linear,
    cosineHill and disc.

    A profile owns its keywords, its checks (including the rejection of an
    unknown keyword) and its echo in the table header.  The classes are
    named constantProfile, linearProfile, ... because Foam::constant (the
    namespace of the physical constants) and Foam::linear (the surface
    interpolation scheme) already exist.

    profile::New selects by a plain if-chain, which is fatal for an unknown
    type: a run-time selection table is more ceremony than a test program
    needs.

SourceFiles
    profiles.C

\*---------------------------------------------------------------------------*/

#ifndef profiles_H
#define profiles_H

#include "dictionary.H"
#include "autoPtr.H"
#include "PtrList.H"
#include "UPtrList.H"
#include "typeInfo.H"
#include "point.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace cyclicRemap
{

/*---------------------------------------------------------------------------*\
                          Class profile Declaration
\*---------------------------------------------------------------------------*/

class profile
{
    // Private Data

        //- The profile's name: the dictionary entry it was read from
        const word name_;


public:

    // Constructors

        //- Construct from name
        explicit profile(const word& name)
        :
            name_(name)
        {}

        //- Disallow default bitwise copy construction
        profile(const profile&) = delete;

        //- Select from the dictionary entry of the profile called name:
        //  the type keyword picks the derived class, which reads and checks
        //  the rest.  Fatal for a name the table cannot carry (it contains
        //  '.', the column separator, or is FoamFile) and for an unknown
        //  type
        static autoPtr<profile> New(const word& name, const dictionary&);


    //- Destructor
    virtual ~profile()
    {}


    // Member Functions

        //- Return the profile's name
        const word& name() const
        {
            return name_;
        }

        //- Return the profile's type name
        virtual const word& type() const = 0;

        //- Return the value of the profile at x
        virtual scalar value(const point& x) const = 0;

        //- Write the profile's echo line of the table header, without the
        //  trailing newline.  The base class writes "# profile <name> type
        //  <type>", derived classes continue it with their parameters
        virtual void write(Ostream&) const;


    // Member Operators

        //- Disallow default bitwise assignment
        void operator=(const profile&) = delete;
};


/*---------------------------------------------------------------------------*\
                       Class constantProfile Declaration
\*---------------------------------------------------------------------------*/

class constantProfile
:
    public profile
{
    // Private Data

        //- The constant value
        scalar value_;


public:

    //- Runtime type information
    TypeNameNoDebug("constant");


    // Constructors

        //- Construct from name and dictionary
        constantProfile(const word& name, const dictionary&);


    // Member Functions

        virtual scalar value(const point& x) const;

        virtual void write(Ostream&) const;
};


/*---------------------------------------------------------------------------*\
                        Class linearProfile Declaration
\*---------------------------------------------------------------------------*/

class linearProfile
:
    public profile
{
    // Private Data

        //- The value at the origin
        scalar value_;

        //- The origin
        vector origin_;

        //- The gradient
        vector gradient_;


public:

    //- Runtime type information
    TypeNameNoDebug("linear");


    // Constructors

        //- Construct from name and dictionary
        linearProfile(const word& name, const dictionary&);

        //- Construct from name and the value, origin and gradient
        linearProfile
        (
            const word& name,
            const scalar value,
            const vector& origin,
            const vector& gradient
        );


    // Member Functions

        virtual scalar value(const point& x) const;

        virtual void write(Ostream&) const;
};


/*---------------------------------------------------------------------------*\
                        Class radialProfile Declaration
\*---------------------------------------------------------------------------*/

//- Base of the profiles that depend on the distance from a line only, so that
//  they do not depend on the coordinate along it (the axis is required,
//  since a distance from a point would make the profile depend on that
//  coordinate again)
class radialProfile
:
    public profile
{
    // Private Data

        //- A point of the line
        vector centre_;

        //- The direction of the line, a unit vector
        vector axis_;

        //- The radius
        scalar radius_;


protected:

    // Constructors

        //- Construct from name, type name and dictionary; known is the whole
        //  set of keywords of the derived class, checked before any is read
        radialProfile
        (
            const word& name,
            const word& type,
            const dictionary&,
            const wordList& known
        );


    // Member Functions

        //- Return the radius
        scalar radius() const
        {
            return radius_;
        }

        //- Return the distance of x from the line through centre along axis
        scalar radialDistance(const point& x) const;

        //- Write the echo line up to and including the radius
        void writeRadial(Ostream&) const;
};


/*---------------------------------------------------------------------------*\
                      Class cosineHillProfile Declaration
\*---------------------------------------------------------------------------*/

class cosineHillProfile
:
    public radialProfile
{
    // Private Data

        //- The value outside the hill
        scalar base_;

        //- The height of the hill above the base
        scalar amplitude_;


public:

    //- Runtime type information
    TypeNameNoDebug("cosineHill");


    // Constructors

        //- Construct from name and dictionary
        cosineHillProfile(const word& name, const dictionary&);


    // Member Functions

        virtual scalar value(const point& x) const;

        virtual void write(Ostream&) const;
};


/*---------------------------------------------------------------------------*\
                         Class discProfile Declaration
\*---------------------------------------------------------------------------*/

class discProfile
:
    public radialProfile
{
    // Private Data

        //- The value inside the radius
        scalar inside_;

        //- The value outside the radius
        scalar outside_;


public:

    //- Runtime type information
    TypeNameNoDebug("disc");


    // Constructors

        //- Construct from name and dictionary
        discProfile(const word& name, const dictionary&);


    // Member Functions

        virtual scalar value(const point& x) const;

        virtual void write(Ostream&) const;
};


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

//- Return a pointer list of const profiles over a profile list
UPtrList<const profile> constProfiles(const PtrList<profile>&);


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace cyclicRemap
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
