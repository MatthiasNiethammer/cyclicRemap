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

#include "profiles.H"
#include "checkKeywords.H"
#include "mathematicalConstants.H"

namespace Foam
{
namespace cyclicRemap
{

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

defineTypeName(constantProfile);
defineTypeName(linearProfile);
defineTypeName(cosineHillProfile);
defineTypeName(discProfile);


// * * * * * * * * * * * * * * * * Selector  * * * * * * * * * * * * * * * * //

autoPtr<profile> profile::New
(
    const word& name,
    const dictionary& dict
)
{
    if (name.find('.') != string::npos || name == "FoamFile")
    {
        FatalIOErrorInFunction(dict)
            << "Profile name '" << name << "' is not allowed: it must not "
            << "contain '.' (the table column separator) and must not be "
            << "FoamFile"
            << exit(FatalIOError);
    }

    const word type(dict.lookup<word>("type"));

    if (type == constantProfile::typeName)
    {
        return autoPtr<profile>(new constantProfile(name, dict));
    }
    else if (type == linearProfile::typeName)
    {
        return autoPtr<profile>(new linearProfile(name, dict));
    }
    else if (type == cosineHillProfile::typeName)
    {
        return autoPtr<profile>(new cosineHillProfile(name, dict));
    }
    else if (type == discProfile::typeName)
    {
        return autoPtr<profile>(new discProfile(name, dict));
    }

    FatalIOErrorInFunction(dict)
        << "Unknown profile type '" << type << "' of profile '" << name
        << "'. Valid types are: " << constantProfile::typeName << ' '
        << linearProfile::typeName << ' ' << cosineHillProfile::typeName
        << ' ' << discProfile::typeName
        << exit(FatalIOError);

    return autoPtr<profile>();
}


// * * * * * * * * * * * * * * * * profile * * * * * * * * * * * * * * * * * //

void profile::write(Ostream& os) const
{
    os  << "# profile " << name_ << " type " << type();
}


// * * * * * * * * * * * * * * * constantProfile * * * * * * * * * * * * * * //

constantProfile::constantProfile
(
    const word& name,
    const dictionary& dict
)
:
    profile(name),
    value_(0)
{
    checkKeywords
    (
        dict,
        wordList({"type", "value"}),
        "profile '" + name + "' of type " + typeName
    );

    value_ = dict.lookup<scalar>("value");
}


scalar constantProfile::value(const point& x) const
{
    return value_;
}


void constantProfile::write(Ostream& os) const
{
    profile::write(os);

    os  << " value " << value_;
}


// * * * * * * * * * * * * * * * * linearProfile  * * * * * * * * * * * * * //

linearProfile::linearProfile
(
    const word& name,
    const dictionary& dict
)
:
    profile(name),
    value_(0),
    origin_(Zero),
    gradient_(Zero)
{
    checkKeywords
    (
        dict,
        wordList({"type", "value", "origin", "gradient"}),
        "profile '" + name + "' of type " + typeName
    );

    value_ = dict.lookup<scalar>("value");
    origin_ = dict.lookup<vector>("origin");
    gradient_ = dict.lookup<vector>("gradient");
}


linearProfile::linearProfile
(
    const word& name,
    const scalar value,
    const vector& origin,
    const vector& gradient
)
:
    profile(name),
    value_(value),
    origin_(origin),
    gradient_(gradient)
{}


scalar linearProfile::value(const point& x) const
{
    return value_ + (gradient_ & (x - origin_));
}


void linearProfile::write(Ostream& os) const
{
    profile::write(os);

    os  << " value " << value_
        << " origin " << origin_.x() << ' ' << origin_.y() << ' '
        << origin_.z()
        << " gradient " << gradient_.x() << ' ' << gradient_.y()
        << ' ' << gradient_.z();
}


// * * * * * * * * * * * * * * * radialProfile  * * * * * * * * * * * * * * //

radialProfile::radialProfile
(
    const word& name,
    const word& type,
    const dictionary& dict,
    const wordList& known
)
:
    profile(name),
    centre_(Zero),
    axis_(Zero),
    radius_(0)
{
    checkKeywords(dict, known, "profile '" + name + "' of type " + type);

    // The axis is required: a distance from a point would make the profile
    // depend on the coordinate along the axis again
    if (!dict.found("axis"))
    {
        FatalIOErrorInFunction(dict)
            << "Profile '" << name << "' of type " << type
            << " requires 'axis' (the line r is measured from)"
            << exit(FatalIOError);
    }

    centre_ = dict.lookup<vector>("centre");
    axis_ = dict.lookup<vector>("axis");
    radius_ = dict.lookup<scalar>("radius");

    if (mag(axis_) < small)
    {
        FatalIOErrorInFunction(dict)
            << "Profile '" << name << "': axis is zero"
            << exit(FatalIOError);
    }

    if (radius_ <= 0)
    {
        FatalIOErrorInFunction(dict)
            << "Profile '" << name << "': radius " << radius_
            << " must be > 0"
            << exit(FatalIOError);
    }

    axis_ /= mag(axis_);
}


scalar radialProfile::radialDistance(const point& x) const
{
    const vector d(x - centre_);
    return mag(d - (d & axis_)*axis_);
}


void radialProfile::writeRadial(Ostream& os) const
{
    os  << " centre " << centre_.x() << ' ' << centre_.y() << ' '
        << centre_.z()
        << " axis " << axis_.x() << ' ' << axis_.y() << ' ' << axis_.z()
        << " radius " << radius_;
}


// * * * * * * * * * * * * * * cosineHillProfile * * * * * * * * * * * * * * //

cosineHillProfile::cosineHillProfile
(
    const word& name,
    const dictionary& dict
)
:
    radialProfile
    (
        name,
        typeName,
        dict,
        wordList({"type", "centre", "axis", "radius", "base", "amplitude"})
    ),
    base_(0),
    amplitude_(0)
{
    base_ = dict.lookup<scalar>("base");
    amplitude_ = dict.lookup<scalar>("amplitude");
}


scalar cosineHillProfile::value(const point& x) const
{
    const scalar rh = min(radialDistance(x), radius())/radius();

    return
        base_
      + amplitude_*0.5*(1 + cos(constant::mathematical::pi*rh));
}


void cosineHillProfile::write(Ostream& os) const
{
    profile::write(os);

    writeRadial(os);

    os  << " base " << base_ << " amplitude " << amplitude_;
}


// * * * * * * * * * * * * * * * * discProfile  * * * * * * * * * * * * * * //

discProfile::discProfile
(
    const word& name,
    const dictionary& dict
)
:
    radialProfile
    (
        name,
        typeName,
        dict,
        wordList({"type", "centre", "axis", "radius", "inside", "outside"})
    ),
    inside_(0),
    outside_(0)
{
    inside_ = dict.lookup<scalar>("inside");
    outside_ = dict.lookup<scalar>("outside");
}


scalar discProfile::value(const point& x) const
{
    return radialDistance(x) < radius() ? inside_ : outside_;
}


void discProfile::write(Ostream& os) const
{
    profile::write(os);

    writeRadial(os);

    os  << " inside " << inside_ << " outside " << outside_;
}


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

UPtrList<const profile> constProfiles
(
    const PtrList<profile>& profiles
)
{
    UPtrList<const profile> ptrs(profiles.size());

    forAll(profiles, i)
    {
        ptrs.set(i, &profiles[i]);
    }

    return ptrs;
}


} // End namespace cyclicRemap
} // End namespace Foam


// ************************************************************************* //
