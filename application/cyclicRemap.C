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

Application
    cyclicRemap

Description
    Cyclic field-remap accuracy tool for OpenFOAM-dev's mesh-to-mesh map.

    Maps a set of named analytic scalar profiles A -> B -> A for nCycles
    cycles through the public fvMeshToFvMesh, with the intersection or the
    nearest engine (the matching engine is refused), and writes a table with
    one row per half cycle of volume-weighted, parallel-reduced diagnostics,
    plus the fields at the chosen cycles.  Its specification is a dictionary;
    a keyword it does not know is fatal.

    With u^0 the initial field on mesh A, one cycle k = 1 .. nCycles is

        v^k = P_AB u^(k-1)   on mesh B,
        u^k = P_BA v^k       on mesh A,

    where P_AB and P_BA are fvMeshToFvMesh::srcToTgt of a VolInternalField
    in the overload without left-over.  What the tool checks and reports:

      - coverage: under the intersection engine every target cell is
        covered by the source cells to within a tolerance, else fatal
      - volume consistency of the cells the mapper works with
      - mapper determinism: a second mapper built the same way maps u^0
        bit for bit identically
      - quadrature accuracy of the exact cell averages, when the initial
        field is a cell average
      - finiteness of every field after every map, else fatal
      - per profile and half cycle, the integral and its drift, the minimum,
        the maximum and the variance, the L1, L2 and Linf norms of the drift
        (against the first cycle's field on the same mesh) and of the error
        (against the exact average), and the integral of each product of
        two profiles

    All sums are compensated and all norms volume-weighted, and the numbers
    are written with 17 digits, so that a run can be reproduced bit for bit.

    The program reads like its cycle.  The pieces are:
    remapSpecification (the dictionary contract), checkKeywords (its
    rejection of an unknown keyword), profiles (the analytic profiles),
    meshData (a mesh and its exact averages), cellAverages (the quadrature),
    compensatedSum (the global sums), remapMaps (the coverage, finite and
    determinism checks and the map of every profile), remapMetrics (a row,
    computed collectively), remapTable (the same row, written by the master
    only) and remapOutput (the fields written at the chosen cycles).

    Only the upstream finiteVolume and meshTools libraries are linked.

Usage
    cyclicRemap [-parallel] [-dict <file>]

    -dict <file>    the specification, absolute or relative to the case
                    (default system/cyclicRemapDict).  A plain dictionary
                    with no FoamFile header.

\*---------------------------------------------------------------------------*/

#include "argList.H"
#include "Time.H"
#include "fvMesh.H"
#include "fvMeshToFvMesh.H"
#include "IFstream.H"
#include "OFstream.H"
#include "clockTime.H"

#include "remapSpecification.H"
#include "meshData.H"
#include "cellAverages.H"
#include "remapMetrics.H"
#include "remapMaps.H"
#include "remapTable.H"
#include "remapOutput.H"

using namespace Foam;
using namespace Foam::cyclicRemap;

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

int main(int argc, char *argv[])
{
    argList::addNote
    (
        "Cyclic field-remap accuracy tool for the fvMeshToFvMesh map"
    );

    argList::addOption
    (
        "dict",
        "file",
        "specification dictionary, absolute or relative to the case "
        "(default system/cyclicRemapDict)"
    );

    #include "setRootCase.H"
    #include "createTime.H"

    // 1. The specification, validated before any mesh is read
    fileName specificationPath
    (
        args.optionLookupOrDefault<fileName>("dict", "system/cyclicRemapDict")
    );

    if (!specificationPath.isAbsolute())
    {
        specificationPath = runTime.globalPath()/specificationPath;
    }

    IFstream specificationStream(specificationPath);

    if (!specificationStream.good())
    {
        FatalErrorInFunction
            << "Cannot open the specification " << specificationPath
            << exit(FatalError);
    }

    const dictionary specificationDict(specificationStream);

    const remapSpecification spec(specificationDict, runTime.globalPath());

    const label nProfiles = spec.profiles().size();

    Info<< "cyclicRemap\n"
        << "    specification : " << specificationPath << nl
        << "    runName       : " << spec.runName() << nl
        << "    meshes        : " << spec.meshA() << " -> " << spec.meshB()
        << nl
        << "    engine        : " << spec.engineName() << nl
        << "    nCycles       : " << spec.nCycles() << nl
        << "    initialisation: " << spec.initialisationName() << nl
        << "    profiles      : " << nProfiles << endl;

    // 2. Both meshes, as mapFieldsPar constructs two: two regions of one case
    const autoPtr<fvMesh> meshAPtr(readMesh(runTime, spec.meshA()));
    const autoPtr<fvMesh> meshBPtr(readMesh(runTime, spec.meshB()));

    meshData mdA(meshAPtr(), spec.meshA());
    meshData mdB(meshBPtr(), spec.meshB());

    Info<< "Mesh " << spec.meshA() << ": " << mdA.nCells() << " cells, volume "
        << mdA.Vtotal() << nl
        << "Mesh " << spec.meshB() << ": " << mdB.nCells() << " cells, volume "
        << mdB.Vtotal() << endl;

    // 3. The two mappers (A,B) and (B,A); the coverage of each target
    const clockTime clock;

    const fvMeshToFvMesh mapAB(mdA.mesh(), mdB.mesh(), spec.engineName());
    const scalar constructionSecondsAB = clock.timeIncrement();

    const fvMeshToFvMesh mapBA(mdB.mesh(), mdA.mesh(), spec.engineName());
    const scalar constructionSecondsBA = clock.timeIncrement();

    coverageStatistics coverageAB = {0, 0, 0};
    coverageStatistics coverageBA = {0, 0, 0};

    if (spec.intersection())
    {
        coverageAB =
            checkCoverage(mapAB, mdA, mdB, "A->B", spec.coverageTolerance());
        coverageBA =
            checkCoverage(mapBA, mdB, mdA, "B->A", spec.coverageTolerance());
    }

    // 4. Volume consistency, u^0 and the exact averages with their
    //    quadrature checks
    mdA.initialise(spec);
    mdB.initialise(spec);

    // The face averages of the profiles on the patches of mesh A, for the
    // cycle-0 field when boundaryValues is faceAverage
    List<List<scalarField>> faceAverages;

    if (spec.faceAverage())
    {
        faceAverages =
            boundaryFaceAverages
            (
                mdA.mesh(),
                spec.quadratureLevel(),
                constProfiles(spec.profiles())
            );
    }

    const List<scalarField> u0(mdA.exactAverage());

    // Mapper determinism: a second (A,B) mapper maps u^0 bitwise identically
    const label nNonDeterministic =
        countNonDeterministic(mapAB, mdA, mdB, spec, u0);

    // 5. The table: header, then one row per half-cycle
    remapTable table
    (
        spec,
        runTime.globalPath()/"postProcessing"/"cyclicRemap"/spec.runName()
    );

    table.writeHeader
    (
        specificationPath,
        mdA,
        mdB,
        coverageAB,
        coverageBA,
        nNonDeterministic
    );

    // Cycle 0: the initial field on A
    List<scalarField> u(u0);
    List<scalarField> v(nProfiles);
    List<scalarField> vFirstCycle(nProfiles);

    table.writeRow(0, 0, mdA, computeRow(spec, mdA, u, u0));
    writeCycle(runTime, spec, mdA, mdB, 0, u, v, faceAverages);

    // 6. The cycles k = 1 .. nCycles:  v^k = P_AB u^(k-1) on B,
    //    u^k = P_BA v^k on A.  Each map is srcToTgt(VolInternalField) without
    //    left-over
    scalar mapSeconds = 0;

    for (label k = 1; k <= spec.nCycles(); ++k)
    {
        clock.timeIncrement();
        mapProfiles(mapAB, mdA, mdB, "A->B", k, spec, u, v);
        mapSeconds += clock.timeIncrement();

        if (k == 1)
        {
            vFirstCycle = v;
        }

        table.writeRow(2*k - 1, k, mdB, computeRow(spec, mdB, v, vFirstCycle));

        clock.timeIncrement();
        mapProfiles(mapBA, mdB, mdA, "B->A", k, spec, v, u);
        mapSeconds += clock.timeIncrement();

        table.writeRow(2*k, k, mdA, computeRow(spec, mdA, u, u0));

        writeCycle(runTime, spec, mdA, mdB, k, u, v, faceAverages);

        if (k % 50 == 0 || k == spec.nCycles())
        {
            Info<< "Cycle " << k << " of " << spec.nCycles() << endl;
        }
    }

    // The wall-clock cost of the maps: the construction of each mapper
    // (which computes the overlaps) and the 2*nCycles maps of all profiles
    if (Pstream::master())
    {
        OFstream timing(table.name().path()/"timing.dat");
        timing.precision(17);

        timing
            << "# wall-clock seconds on the master process\n"
            << "# mapperConstructionAB, mapperConstructionBA: the construction "
            << "of each mapper, which computes the overlaps\n"
            << "# mapSeconds: all maps of all profiles, "
            << "without the diagnostics and the output\n"
            << "mapperConstructionAB " << constructionSecondsAB << '\n'
            << "mapperConstructionBA " << constructionSecondsBA << '\n'
            << "maps " << 2*spec.nCycles() << '\n'
            << "mapSeconds " << mapSeconds << '\n'
            << "secondsPerMap " << mapSeconds/(2*spec.nCycles()) << endl;
    }

    Info<< "Mappers constructed in " << constructionSecondsAB << " s and "
        << constructionSecondsBA << " s, "
        << 2*spec.nCycles() << " maps in " << mapSeconds << " s" << nl
        << "Table: " << table.name() << nl
        << "End\n" << endl;

    return 0;
}


// ************************************************************************* //
