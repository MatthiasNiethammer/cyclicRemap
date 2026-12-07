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
    Foam::cyclicRemap::remapSpecification

Description
    The specification of one cyclic-remap run: the run name, the two meshes,
    the mapping engine, the initialisation, the cycles, the boundary values,
    the profiles and the products.

    The whole specification is validated before any mesh is read.  An
    unknown keyword is fatal, as is every unsupported combination of
    keywords; nothing is silently defaulted or ignored.

    The enumerated keywords are NamedEnum; the engine 'matching' keeps its
    own message, since it is a recognised OpenFOAM engine that this tool
    refuses.

SourceFiles
    remapSpecification.C

\*---------------------------------------------------------------------------*/

#ifndef remapSpecification_H
#define remapSpecification_H

#include "dictionary.H"
#include "NamedEnum.H"
#include "labelList.H"
#include "labelPair.H"
#include "profiles.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace cyclicRemap
{

/*---------------------------------------------------------------------------*\
                     Class remapSpecification Declaration
\*---------------------------------------------------------------------------*/

class remapSpecification
{
public:

    // Public Data Types

        //- The mapping engine (matching is refused)
        enum class engineType
        {
            intersection,
            nearest
        };

        //- How the initial field is taken from the profiles
        enum class initialisationType
        {
            cellAverage,
            pointSample
        };

        //- The patch values of the cycle-0 field: the value of the adjacent
        //  cell (zeroGradient) or the face average of the profile
        //  (faceAverage)
        enum class boundaryValuesType
        {
            zeroGradient,
            faceAverage
        };


private:

    // Private Data

        //- The names of the engines
        static const NamedEnum<engineType, 2> engineTypeNames_;

        //- The names of the initialisations
        static const NamedEnum<initialisationType, 2>
            initialisationTypeNames_;

        //- The names of the boundary-value treatments
        static const NamedEnum<boundaryValuesType, 2>
            boundaryValuesTypeNames_;

        //- The default coverage tolerance
        static const scalar defaultCoverageTolerance_;

        //- The largest admissible coverage tolerance: a looser tolerance
        //  would accept a map that does not cover its target
        static const scalar maxCoverageTolerance_;

        word runName_;

        word meshA_;

        word meshB_;

        engineType engine_;

        initialisationType initialisation_;

        label nCycles_;

        labelList writeCycles_;

        scalar coverageTolerance_;

        label quadratureLevel_;

        boundaryValuesType boundaryValues_;

        PtrList<profile> profiles_;

        List<labelPair> products_;


public:

    // Constructors

        //- Construct from the specification dictionary and the global case
        //  path (where postProcessing/cyclicRemap/<runName> must not exist
        //  yet).  Collective: the existence test is reduced
        remapSpecification
        (
            const dictionary&,
            const fileName& globalPath
        );

        //- Disallow default bitwise copy construction
        remapSpecification(const remapSpecification&) = delete;


    // Member Functions

        // Access

            const word& runName() const
            {
                return runName_;
            }

            //- The region of mesh A
            const word& meshA() const
            {
                return meshA_;
            }

            //- The region of mesh B
            const word& meshB() const
            {
                return meshB_;
            }

            //- The name of the engine, as fvMeshToFvMesh takes it
            const word& engineName() const
            {
                return engineTypeNames_[engine_];
            }

            const word& initialisationName() const
            {
                return initialisationTypeNames_[initialisation_];
            }

            const word& boundaryValuesName() const
            {
                return boundaryValuesTypeNames_[boundaryValues_];
            }

            label nCycles() const
            {
                return nCycles_;
            }

            //- The cycles whose fields are written, strictly increasing
            const labelList& writeCycles() const
            {
                return writeCycles_;
            }

            //- The coverage tolerance: used under the intersection engine only
            scalar coverageTolerance() const
            {
                return coverageTolerance_;
            }

            //- The quadrature level: used under cellAverage only, else -1
            label quadratureLevel() const
            {
                return quadratureLevel_;
            }

            const PtrList<profile>& profiles() const
            {
                return profiles_;
            }

            //- The products: pairs of indices into the profiles
            const List<labelPair>& products() const
            {
                return products_;
            }

            bool cellAverage() const
            {
                return initialisation_ == initialisationType::cellAverage;
            }

            bool intersection() const
            {
                return engine_ == engineType::intersection;
            }

            //- True if the patch entries of the written fields carry the face
            //  averages of the profile (cycle-0 write only)
            bool faceAverage() const
            {
                return boundaryValues_ == boundaryValuesType::faceAverage;
            }

            //- Return true if the fields of this cycle are written
            bool writeCycle(const label cycle) const;


    // Member Operators

        //- Disallow default bitwise assignment
        void operator=(const remapSpecification&) = delete;
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace cyclicRemap
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
