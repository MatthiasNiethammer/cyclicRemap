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
    Foam::cyclicRemap::fieldMetrics
    Foam::cyclicRemap::remapRow

Description
    The volume-weighted, parallel-reduced diagnostics of one table row: the
    metrics of every profile and the integrals of every product.

    Computing a row is collective and separate from writing it: computeRow()
    is called by every rank and returns a remapRow; the table writes it on
    the master only (remapTable).

SourceFiles
    remapMetrics.C

\*---------------------------------------------------------------------------*/

#ifndef remapMetrics_H
#define remapMetrics_H

#include "scalarField.H"
#include "meshData.H"
#include "remapSpecification.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace cyclicRemap
{

/*---------------------------------------------------------------------------*\
                         Class fieldMetrics Declaration
\*---------------------------------------------------------------------------*/

//- The metrics of one field: <f> = gSum(V f)/gSum(V); absIntegral =
//  gSum(V|f|); Var(u) = <(u - <u>)^2>;
//  L1(e) = <|e|>, L2(e) = <e^2>^(1/2), Linf(e) = gMax|e|.  The drift is
//  measured against the drift reference of the half cycle, the error against
//  the exact average of the mesh
struct fieldMetrics
{
    scalar integral;
    scalar absIntegral;
    scalar minimum;
    scalar maximum;
    scalar variance;
    scalar L1Drift;
    scalar L2Drift;
    scalar LinfDrift;
    scalar L1Error;
    scalar L2Error;
    scalar LinfError;
};


/*---------------------------------------------------------------------------*\
                           Class remapRow Declaration
\*---------------------------------------------------------------------------*/

//- One row of the table: the metrics of every profile and the integral of
//  every product on one mesh at one half cycle
struct remapRow
{
    //- Per profile
    List<fieldMetrics> metrics;

    //- Per product, gSum(V*a*b) of its two profiles
    scalarList productIntegrals;
};


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

//- Return the metrics of the field f against the drift and error references.
//  Collective
fieldMetrics computeMetrics
(
    const scalarField& V,
    const scalar Vtotal,
    const scalarField& f,
    const scalarField& driftRef,
    const scalarField& errorRef
);

//- Return the row of the profile fields f on the mesh, with the drift
//  measured against driftRef.  Collective: every rank calls it, and nothing
//  collective is left to the master-only writing of the row
remapRow computeRow
(
    const remapSpecification& spec,
    const meshData& md,
    const List<scalarField>& f,
    const List<scalarField>& driftRef
);


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace cyclicRemap
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
