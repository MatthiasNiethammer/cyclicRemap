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

#include "remapMetrics.H"
#include "compensatedSum.H"
#include "PstreamReduceOps.H"

namespace Foam
{
namespace cyclicRemap
{

// * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * * //

fieldMetrics computeMetrics
(
    const scalarField& V,
    const scalar Vtotal,
    const scalarField& f,
    const scalarField& driftRef,
    const scalarField& errorRef
)
{
    fieldMetrics metrics;

    metrics.integral = volumeIntegral(V, f);

    compensatedSum absSum;
    forAll(f, i)
    {
        absSum.add(V[i]*mag(f[i]));
    }
    metrics.absIntegral = absSum.global();

    scalar minimum = great;
    scalar maximum = -great;
    forAll(f, i)
    {
        minimum = min(minimum, f[i]);
        maximum = max(maximum, f[i]);
    }
    reduce(minimum, minOp());
    reduce(maximum, maxOp());
    metrics.minimum = minimum;
    metrics.maximum = maximum;

    const scalar mean = metrics.integral/Vtotal;
    compensatedSum varianceSum;
    compensatedSum driftSum1, driftSum2;
    compensatedSum errorSum1, errorSum2;
    scalar driftMax = 0;
    scalar errorMax = 0;

    forAll(f, i)
    {
        const scalar deviation = f[i] - mean;
        varianceSum.add(V[i]*deviation*deviation);

        const scalar drift = f[i] - driftRef[i];
        driftSum1.add(V[i]*mag(drift));
        driftSum2.add(V[i]*drift*drift);
        driftMax = max(driftMax, mag(drift));

        const scalar error = f[i] - errorRef[i];
        errorSum1.add(V[i]*mag(error));
        errorSum2.add(V[i]*error*error);
        errorMax = max(errorMax, mag(error));
    }

    reduce(driftMax, maxOp());
    reduce(errorMax, maxOp());

    metrics.variance = varianceSum.global()/Vtotal;
    metrics.L1Drift = driftSum1.global()/Vtotal;
    metrics.L2Drift = sqrt(driftSum2.global()/Vtotal);
    metrics.LinfDrift = driftMax;
    metrics.L1Error = errorSum1.global()/Vtotal;
    metrics.L2Error = sqrt(errorSum2.global()/Vtotal);
    metrics.LinfError = errorMax;

    return metrics;
}


remapRow computeRow
(
    const remapSpecification& spec,
    const meshData& md,
    const List<scalarField>& f,
    const List<scalarField>& driftRef
)
{
    remapRow row;

    row.metrics.setSize(spec.profiles().size());

    forAll(row.metrics, ip)
    {
        row.metrics[ip] =
            computeMetrics
            (
                md.V(),
                md.Vtotal(),
                f[ip],
                driftRef[ip],
                md.exactAverage()[ip]
            );
    }

    row.productIntegrals.setSize(spec.products().size());

    forAll(row.productIntegrals, ip)
    {
        row.productIntegrals[ip] =
            volumeIntegral
            (
                md.V(),
                f[spec.products()[ip].first()],
                f[spec.products()[ip].second()]
            );
    }

    return row;
}


} // End namespace cyclicRemap
} // End namespace Foam


// ************************************************************************* //
