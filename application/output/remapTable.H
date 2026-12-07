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
    Foam::cyclicRemap::remapTable

Description
    The table of a cyclic-remap run:
    postProcessing/cyclicRemap/<runName>/table.dat, a header of '#' lines
    followed by one row per half cycle, written with 17 digits.

    The table is a pure writer.  Every rank constructs it and calls its
    functions, but only the master opens the file and writes; nothing in it
    is collective.  The rows are computed beforehand, collectively, by
    computeRow().

    It keeps the baselines of the integrals, which are those of the first row
    (half cycle 0).  The column names and the header keys are read by
    scripts/cyclicremap-reduce.py, so they must not be renamed without it.

SourceFiles
    remapTable.C

\*---------------------------------------------------------------------------*/

#ifndef remapTable_H
#define remapTable_H

#include "OFstream.H"
#include "remapMetrics.H"
#include "remapMaps.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace cyclicRemap
{

/*---------------------------------------------------------------------------*\
                          Class remapTable Declaration
\*---------------------------------------------------------------------------*/

class remapTable
{
    // Private Data

        //- The specification
        const remapSpecification& spec_;

        //- The table file
        const fileName name_;

        //- The stream, on the master only
        autoPtr<OFstream> osPtr_;

        //- Per profile, the integral of the first row
        scalarList integral0_;

        //- Per product, the integral of the first row
        scalarList productIntegral0_;


public:

    // Constructors

        //- Construct from the specification and the directory of the table,
        //  which the master creates
        remapTable
        (
            const remapSpecification& spec,
            const fileName& tableDir
        );

        //- Disallow default bitwise copy construction
        remapTable(const remapTable&) = delete;


    // Member Functions

        //- Return the name of the table file
        const fileName& name() const
        {
            return name_;
        }

        //- Write the header and the column names
        void writeHeader
        (
            const fileName& specificationPath,
            const meshData& mdA,
            const meshData& mdB,
            const coverageStatistics& coverageAB,
            const coverageStatistics& coverageBA,
            const label nNonDeterministic
        );

        //- Write the row of half cycle half of cycle cycle on mesh md.  The
        //  first row (half 0) sets the baselines of the integral drifts
        void writeRow
        (
            const label half,
            const label cycle,
            const meshData& md,
            const remapRow& row
        );


    // Member Operators

        //- Disallow default bitwise assignment
        void operator=(const remapTable&) = delete;
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace cyclicRemap
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
