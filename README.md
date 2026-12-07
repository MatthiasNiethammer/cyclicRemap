# cyclicRemap

A benchmark for moving cell fields between two meshes with OpenFOAM-dev's
mesh-to-mesh map (`fvMeshToFvMesh`, engines `intersection` and `nearest`).

The application `cyclicRemap` maps analytic fields `A → B → A` over and over,
as happens when a mesh is adapted repeatedly during a run, and measures after
every map

- the **error** against the exact cell averages (L1, L2, Linf),
- the **conservation** of the field's integral,
- the **overshoot** beyond the field's range,
- the **cost** of the maps (wall-clock).

Four tutorials run it on four mesh pairs. Their results are printed next to
reference values that OpenFOAM v2206 (ESI) gave for the same test with its
`cellVolumeWeight` and `correctedCellVolumeWeight` maps. The comparison is
written up in [report/remap-methods-comparison.md](report/remap-methods-comparison.md).

## Requirements

- OpenFOAM-dev, built, with its environment sourced
  (`source <OpenFOAM-dev>/etc/bashrc`). Developed and run against commit
  `84333c37c7`.
- `python3` (standard library only) for the summary.

## Build

```bash
./Allwmake          # installs cyclicRemap into $FOAM_USER_APPBIN
./Allwclean         # removes the build
```

## Run the benchmark

```bash
cd tutorials
./Allrun            # all four cases, then the summary: tutorials/results.md
./Allclean
```

A case can be run on its own (`cd tutorials/nestedPair && ./Allrun`). Each case
makes its meshes with `blockMesh`, runs four 250-cycle remaps, four at a time
(`JOBS=n ./Allrun` changes that), and writes `results.md`. One run takes about
a minute; the whole benchmark takes about five minutes on four cores. Run `./Allclean`
before running again: a run never overwrites an earlier one and stops if its
name is taken.

`APP=/path/to/cyclicRemap ./Allrun` uses another build of the application.

| case | meshes | what it tests |
|---|---|---|
| `nestedPair` | 60², 120² hexahedra | every fine cell lies inside one coarse cell |
| `nonNestedPair` | 60², 93² hexahedra | faces of the two meshes meet only on two planes: the generic case |
| `polygonalPair` | 60² hexahedra, 12 625 polygonal prisms | a mesh of the kind general-purpose meshers make |
| `controlPair` | 60², 113² hexahedra | the polygonal pair's resolution on hexahedra |

Each case runs both directions (`A → B → A` and `B → A → B`) with both engines:
four runs.

### What a case writes

| | |
|---|---|
| `results.md` | the summary: error after one map, one round trip and 250 round trips, gain over first order, overshoot, conservation drift, cost; the ESI reference rows beside the measured rows |
| `postProcessing/cyclicRemap/<run>/table.dat` | the full table of one run: one row per half cycle, every metric of every profile at 17 digits |
| `postProcessing/cyclicRemap/<run>/timing.dat` | the wall-clock cost of the run's maps |
| `logs/` | one log per step |
| `0/`, `1/`, `250/` | the fields at those cycles, `<profile>.<run>` in `<mesh>/` |

`python3 scripts/summary.py --sheets tutorials/<case>...` additionally prints
one complete sheet per order and profile.

## Layout

```
application/      the application: sources and Make/
tutorials/        four cases, each with Allrun, Allclean, system/ (dictionaries)
scripts/          summary.py, the table maker
reference/        ESI OpenFOAM v2206 values: esi-v2206.csv, esi-v2206-timing.csv
report/           the comparison report and the complete sheets
```

## The application

```
cyclicRemap [-parallel] [-dict <file>]       default system/cyclicRemapDict
```

The dictionary names two regions of the case (`meshA`, `meshB`; meshes made
with `blockMesh -region`, or any polyMesh under `constant/<region>/polyMesh`),
the engine, the number of cycles and the profiles to map:

| keyword | meaning |
|---|---|
| `runName` | name of the run; the output goes to `postProcessing/cyclicRemap/<runName>` |
| `meshA`, `meshB` | the two regions |
| `engine` | `intersection` (conservative, first order) or `nearest` |
| `nCycles` | number of `A → B → A` cycles |
| `writeCycles` | cycles whose fields are written, strictly increasing |
| `initialisation` | `cellAverage` (exact cell averages of the profiles, by quadrature) or `pointSample` |
| `quadratureLevel` | subdivision of the quadrature for `cellAverage` |
| `boundaryValues` | patch values of the written cycle-0 field: `zeroGradient` or `faceAverage` |
| `coverageTolerance` | `intersection` only: the largest accepted deficit of a target cell's covered fraction (default `1e-9`; the run stops if a cell is covered less) |
| `profiles` | named profiles of type `constant`, `linear`, `cosineHill`, `disc` |
| `products` | pairs of profiles whose product integral is also tabulated (may be empty) |

An unknown keyword is an error. The engine `matching` is refused: it couples
identical meshes only.

What the run checks and writes: coverage of every target cell, the volume
consistency of the meshes, that a second mapper maps bit for bit identically,
the accuracy of the quadrature, finiteness of every field after every map;
then per profile and half cycle the integral and its drift, minimum, maximum,
variance, the L1, L2 and Linf norms of the drift and of the error, and the
integral of each product. All sums are compensated. The cost of the maps is
written to `timing.dat`.

## The polygonal mesh

`tutorials/polygonalPair/constant/poly` is stored: a cfMesh (OpenFOAM v2206
`pMesh`) mesh of a box, whose bottom boundary was extruded into one layer of
the slab's thickness; 12 625 cells, 6 696 with a quadrilateral and 5 929 with
an octagonal base. A mesher run again gives the same cell count but a different
numbering, so the stored mesh is what the benchmark uses.

## Licence

OpenFOAM is free software under the GNU General Public Licence, version 3 or
later; so is this repository. The source files carry the OpenFOAM banner.
