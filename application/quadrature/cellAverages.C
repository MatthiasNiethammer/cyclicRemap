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

#include "cellAverages.H"
#include "volFields.H"
#include "PstreamReduceOps.H"

namespace Foam
{
namespace cyclicRemap
{

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

const scalar quadratureAccumulator::tetRuleA_ =
    (5 + 3*sqrt(scalar(5)))/20;

const scalar quadratureAccumulator::tetRuleB_ =
    (5 - sqrt(scalar(5)))/20;


// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

quadratureAccumulator::quadratureAccumulator
(
    const UPtrList<const profile>& profiles
)
:
    profiles_(profiles),
    sumW_(0),
    sumWU_(profiles.size(), 0),
    maxAbsU_(profiles.size(), 0),
    nPoints_(0)
{}


cellAverages::cellAverages
(
    const fvMesh& mesh,
    const label level,
    const UPtrList<const profile>& profiles
)
:
    average_(profiles.size()),
    maxAbs_(profiles.size()),
    sumW_(mesh.nCells()),
    nPointsMax_(0)
{
    const pointField& points = mesh.points();
    const faceList& faces = mesh.faces();
    const cellList& cells = mesh.cells();
    const vectorField& C = mesh.C();
    const vectorField& faceCentres = mesh.faceCentres();

    forAll(average_, ip)
    {
        average_[ip].setSize(mesh.nCells());
        maxAbs_[ip].setSize(mesh.nCells());
    }

    quadratureAccumulator accumulator(profiles);

    forAll(cells, celli)
    {
        accumulator.reset();

        const cell& cellFaces = cells[celli];

        forAll(cellFaces, cellFacei)
        {
            const label facei = cellFaces[cellFacei];
            const face& f = faces[facei];

            forAll(f, facePointi)
            {
                accumulator.addTet
                (
                    C[celli],
                    faceCentres[facei],
                    points[f[facePointi]],
                    points[f.nextLabel(facePointi)],
                    level
                );
            }
        }

        sumW_[celli] = accumulator.sumW();
        nPointsMax_ = max(nPointsMax_, accumulator.nPoints());

        forAll(profiles, ip)
        {
            average_[ip][celli] = accumulator.sumWU()[ip]/accumulator.sumW();
            maxAbs_[ip][celli] = accumulator.maxAbsU()[ip];
        }
    }

    reduce(nPointsMax_, maxOp());
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

void quadratureAccumulator::reset()
{
    sumW_ = 0;
    sumWU_ = 0;
    maxAbsU_ = 0;
    nPoints_ = 0;
}


void quadratureAccumulator::addTet
(
    const point& a,
    const point& b,
    const point& c,
    const point& d,
    const label level
)
{
    if (level > 0)
    {
        const point m01(0.5*(a + b));
        const point m02(0.5*(a + c));
        const point m03(0.5*(a + d));
        const point m12(0.5*(b + c));
        const point m13(0.5*(b + d));
        const point m23(0.5*(c + d));

        addTet(a, m01, m02, m03, level - 1);
        addTet(b, m01, m12, m13, level - 1);
        addTet(c, m02, m12, m23, level - 1);
        addTet(d, m03, m13, m23, level - 1);

        addTet(m01, m23, m02, m12, level - 1);
        addTet(m01, m23, m12, m13, level - 1);
        addTet(m01, m23, m13, m03, level - 1);
        addTet(m01, m23, m03, m02, level - 1);

        return;
    }

    const scalar volume = mag(((b - a) ^ (c - a)) & (d - a))/6;
    const scalar weight = volume/4;
    const point vertexSum(a + b + c + d);

    const point quadraturePoints[4] =
    {
        tetRuleA_*a + tetRuleB_*(vertexSum - a),
        tetRuleA_*b + tetRuleB_*(vertexSum - b),
        tetRuleA_*c + tetRuleB_*(vertexSum - c),
        tetRuleA_*d + tetRuleB_*(vertexSum - d)
    };

    for (label iq = 0; iq < 4; ++iq)
    {
        sumW_ += weight;
        ++nPoints_;

        forAll(profiles_, ip)
        {
            const scalar value = profiles_[ip].value(quadraturePoints[iq]);
            sumWU_[ip] += weight*value;
            maxAbsU_[ip] = max(maxAbsU_[ip], mag(value));
        }
    }
}


void quadratureAccumulator::addTri
(
    const point& a,
    const point& b,
    const point& c,
    const label level
)
{
    if (level > 0)
    {
        const point m01(0.5*(a + b));
        const point m02(0.5*(a + c));
        const point m12(0.5*(b + c));

        addTri(a, m01, m02, level - 1);
        addTri(b, m01, m12, level - 1);
        addTri(c, m02, m12, level - 1);
        addTri(m01, m12, m02, level - 1);

        return;
    }

    const scalar weight = mag((b - a) ^ (c - a))/2/3;

    const point quadraturePoints[3] =
    {
        0.5*(a + b),
        0.5*(b + c),
        0.5*(c + a)
    };

    for (label iq = 0; iq < 3; ++iq)
    {
        sumW_ += weight;
        ++nPoints_;

        forAll(profiles_, ip)
        {
            sumWU_[ip] += weight*profiles_[ip].value(quadraturePoints[iq]);
        }
    }
}


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

List<List<scalarField>> boundaryFaceAverages
(
    const fvMesh& mesh,
    const label level,
    const UPtrList<const profile>& profiles
)
{
    const pointField& points = mesh.points();
    const faceList& faces = mesh.faces();
    const vectorField& faceCentres = mesh.faceCentres();
    const fvBoundaryMesh& patches = mesh.boundary();

    List<List<scalarField>> values(profiles.size());
    forAll(values, ip)
    {
        values[ip].setSize(patches.size());
    }

    quadratureAccumulator accumulator(profiles);

    forAll(patches, patchi)
    {
        const fvPatch& patch = patches[patchi];

        forAll(values, ip)
        {
            values[ip][patchi].setSize(patch.size());
        }

        forAll(patch, i)
        {
            const label facei = patch.start() + i;
            const face& f = faces[facei];

            accumulator.reset();

            forAll(f, facePointi)
            {
                accumulator.addTri
                (
                    faceCentres[facei],
                    points[f[facePointi]],
                    points[f.nextLabel(facePointi)],
                    level
                );
            }

            forAll(profiles, ip)
            {
                values[ip][patchi][i] =
                    accumulator.sumWU()[ip]/accumulator.sumW();
            }
        }
    }

    return values;
}


} // End namespace cyclicRemap
} // End namespace Foam


// ************************************************************************* //
