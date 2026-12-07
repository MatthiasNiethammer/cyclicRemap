# Remapping cell fields between meshes: OpenFOAM-dev's `intersection` and `nearest` maps against ESI's `cellVolumeWeight` and `correctedCellVolumeWeight`

**Date.** 2026-12-07. **Status.** The dev numbers are measured by the tutorials
of this repository and reproduce with `Allrun`; the ESI numbers are reference
values, stored in `reference/`. **Codes.** OpenFOAM has two development lines:
**dev**, the OpenFOAM Foundation's development line (openfoam.org), here at
commit `84333c37c7`; and **ESI**, the OpenCFD/ESI line (openfoam.com), here
release v2206 with its library unmodified. "dev" and "ESI" below name the
line a method comes from.
**Who this is for.** Anyone who has to choose or design a field-mapping
method for meshes that change during a run (adaptive or repeated
remeshing). It assumes familiarity with cell-centred finite volumes, not with
either code's internals. Every quantity is defined before it is used.

---

## 1. Summary

**Question.** When a cell field is moved from one mesh to another, how accurate
is the result, is the field's integral conserved, does the field stay within
its physical range, and what does the map cost? And what happens when the same
field is moved back and forth 250 times, as it is when a mesh is adapted
repeatedly during a run? Five methods are compared:

- **dev `intersection`**: OpenFOAM-dev's conservative mesh-to-mesh map.
- **ESI `cellVolumeWeight`**: ESI's conservative first-order map.
- **ESI `correctedCellVolumeWeight`**, with two gradient schemes:
  - **corrected**: the unlimited `Gauss linear` gradient;
  - **limited**: the limited `cellLimited Gauss linear 1` gradient.
- **dev `nearest`**: a non-conservative baseline.

ESI's methods map boundary values with `faceAreaWeightAMI`. Each was run with
two treatments of the walls (`zeroGradient` and `calculated`, §3.5), because
the gradient correction is sensitive to them.

**Answers.**

1. **ESI `cellVolumeWeight` and dev `intersection` are the same operator.**
   Over all 8 mesh-pair orders, 4 profiles, both meshes and every written cycle
   up to 250, the two codes' fields differ by at most **2.6e-13**. That is
   floating-point round-off, at least 10⁴ times smaller than any difference
   between two methods that the three-digit tables below can show. So everything
   said about dev `intersection` here holds for ESI `cellVolumeWeight`, and
   vice versa (§6). The rest of the report shows one row for both.
2. **The gradient correction is much more accurate, on Cartesian and on
   polygonal meshes alike.** After 250 round trips, ESI's corrected and
   limited maps have:
   - an L1 error 15 to 153 times lower than first order on the three smooth
     profiles;
   - an error 0.96 to 4.6 times lower on a discontinuous disc: once (the
     unlimited map, on one nested order) slightly worse than first order.

   The median gains on the polygonal mesh (22–55) are comparable to those on
   a hexahedral control mesh of the same resolution (25–36). They are larger
   on the hills and smaller on the linear profile, where the polygonal mesh's
   gradient is no longer exact (§7.3, §7.4).
3. **All the conservative maps conserve.** The relative change of the field's
   integral after 250 round trips is:
   - at most 3.7e-15 for dev `intersection` and at most 1.01e-13 for the ESI
     maps on the Cartesian pairs;
   - at most 4.9e-8 for dev `intersection` and 4.0e-9 for the ESI maps on the
     polygonal pair, where both codes deliberately discard 60 tiny overlaps, of
     total area 3.4e-9 (§5.4).

   dev `nearest` is not conservative: it loses or gains up to 1.1 % of the
   integral.
4. **The price of the correction is overshoot, and limiting reduces it without
   removing it.**
   - First order never leaves the profile's range (0 % on all 32 test
     sheets), and neither does dev `nearest`.
   - The unlimited corrected map overshoots a discontinuity by 10.9–16.2 % of
     its range, and smooth profiles by at most 0.44 %.
   - The limited map overshoots the discontinuity by 1.6–5.4 % on the
     non-nested, polygonal and control pairs and by about 1e-10 % on the
     nested pair. It overshoots smooth profiles by at most 0.027 %.

   Neither ESI map guarantees bounds (§3.4).
5. **The wall treatment matters for fields that vary at the walls, and
   neither treatment wins everywhere.**
   - Exact wall values (`calculated`) make the corrected maps exact for a
     linear field in one map from a uniform hexahedral mesh, up to the
     dropped slivers on the polygonal pair (§7.3).
   - They give the lower L1 error after 250 round trips on the wide hill on
     every pair.
   - `zeroGradient` walls give the lower peak (Linf) error after 250 round
     trips on the linear profile on every pair except the nested one (§7.2).
   - For fields that vanish near the walls (narrow hill, disc) the two
     treatments are identical after one map and differ only in the third
     significant digit after 250 round trips.
6. **dev `nearest` does not accumulate error, but its error is not small.**
   On the orders that start on the finer or polygonal mesh of the non-nested,
   polygonal and control pairs its 250-round-trip L1 error is 3.9–19 times
   lower than first order's, because its cycle stops changing the field after
   one round trip; on the orders that start on the coarser mesh the cycle is the
   identity. Against that, one map has 1.1–18 times first order's L1 error
   (median about 2.8 over the 24 sheets of the pairs but the nested one), and the integral
   changes by up to 1.1 %. On the nested pair first order does not accumulate
   either, and `nearest` is worse (gain 0.74–0.88).
7. **Cost.** (§7.6) dev builds a mapper once per direction: 1.3–3.3 s for the
   intersection engine on these meshes (3 600–14 400 cells), 0.09–0.25 s for
   `nearest`; applying it to the five profiles then takes 0.19–0.42 ms
   (`intersection`) or 0.12–0.18 ms (`nearest`). ESI's utility is run once per
   map and takes 1.9–4.8 s wall-clock per call, including reading and writing.
   The two numbers are not like for like (§5.5). Within ESI the second-order
   maps cost about the same as first order's: 0.7–1.1 times its time per call.

**Pros and cons in one table** (numbers are ranges over the test sheets,
§5.1; "gain" is first-order error ÷ method error, so higher is better):

| method | accuracy after 250 round trips (L1 gain) | conservation (worst relative drift) | overshoot (worst, % of range) | cost | in short |
|---|---|---|---|---|---|
| dev `intersection` = ESI `cellVolumeWeight` | 1 (the baseline); its error grows 8–63-fold from cycle 1 to cycle 250 on every pair except the nested one | 3.7e-15 (Cartesian), 4.9e-8 (polygonal) | 0 | mapper 1.3–3.3 s per direction, then 0.2–0.4 ms per map (dev); 2.3–4.3 s per call (ESI) | exactly conservative, never overshoots, but diffusive: errors accumulate with every remap |
| ESI corrected, Gauss linear | 15–153 smooth; 0.96–3.7 disc | 1e-13 (Cartesian), 3.6e-9 (polygonal) | 16.2 (disc), 0.44 (smooth) | 0.7–1.1 × first order's call | the lowest peak (Linf) error on the linear and narrow-hill profiles; overshoots discontinuities; once (disc, nested 120→60, a fine→coarse→fine round trip) slightly worse than first order in L1 |
| ESI limited, cellLimited Gauss linear 1 | 15–150 smooth; 1.6–4.6 disc | 1e-13 (Cartesian), 4.0e-9 (polygonal) | 5.4 (disc), 0.027 (smooth) | 0.7–1.1 × first order's call | the lowest L1 error on the discontinuity and on the narrow peak; with `calculated` walls also the lowest peak error on the wide hill on the polygonal and control pairs; disc overshoot reduced 2.6–7.3-fold (to about 1e-10 % on the nested pair) but not removed; flattens smooth peaks (Linf after 250 round trips 2–5 times the unlimited map's on the narrow hill) |
| dev `nearest` | on the orders that start on the finer or polygonal mesh, 3.9–19 (its error stops growing after one cycle); on the others not meaningful (§7.3); one map: L1 error 1.1–18 times first order's | 1.1e-2 | 0 | mapper 0.09–0.25 s per direction, then 0.12–0.18 ms per map | not conservative and inaccurate in one map, but it does not accumulate error; never overshoots |


---

## 2. The problem

A remap takes a cell field `u` on a source mesh `A` and produces a field `v` on
a target mesh `B` covering the same domain. Four properties matter:

- **Accuracy**: how close `v` is to the exact cell averages of the underlying
  function on `B`.
- **Conservation**: whether the integral `Σ V u` is unchanged. For a phase
  fraction or a species mass fraction, a change in the integral is a mass
  source.
- **Boundedness**: whether `v` stays within the physical range of `u`. A phase
  fraction must stay in `[0, 1]`. Simply clipping it back destroys
  conservation. A repair that also conserves needs a separate redistribution
  step, so a map that stays bounded by itself is preferable.
- **Cost**: what building and applying the map costs.

A run with adaptive remeshing maps the same field many times, so a small error
per map can accumulate. The test therefore maps a field from `A` to `B` and back
to `A` (one **round trip**, or **cycle**) 250 times, and measures the properties
after one map, after one round trip and after 250 round trips.

---

## 3. The methods

### 3.1 Overlap volumes

For a target cell `t` of `B` and a source cell `s` of `A`, let

    W_ts = volume of (t ∩ s)

be their overlap volume, and `V_t`, `V_s` the cell volumes. The two meshes
cover the same domain, so `Σ_s W_ts = V_t` and `Σ_t W_ts = V_s` when every
overlap is kept.

### 3.2 First order: dev `intersection` and ESI `cellVolumeWeight`

Both codes compute

    v_t = Σ_s W_ts u_s / Σ_s W_ts                                    (1)

which is the volume-weighted average of the source values over the target cell.
**Properties.**
- (1) is a convex combination, so `v` stays within the range of `u` and a
  constant is reproduced exactly.
- If every overlap is kept, `Σ_t V_t v_t = Σ_s V_s u_s`: the integral is
  conserved exactly (to round-off).
- The map is first order: it treats `u` as constant within each source cell,
  so it smears gradients. Repeated round trips act like a diffusion, and the
  error grows with every cycle.

**The keep threshold.** Both codes drop an overlap whose volume is at most
`10⁻⁶` of the source cell's volume, and divide by the sum of the kept
overlaps. This avoids degenerate slivers. On meshes
whose faces cross at grazing angles it drops a tiny part of the overlap
volume, and with it a tiny part of the integral (§5.4).

**Why the two codes agree.** Both use formula (1), the same keep threshold and
the same division by the kept weight sum. They differ only in floating-point
details of the overlap computation and of the summation order. §6 gives the
measured difference: round-off.

### 3.3 Second order: ESI `correctedCellVolumeWeight`

The corrected map reconstructs a linear function inside each source cell and
averages it over each overlap:

    v_t = Σ_s W_ts [ u_s + (∇u)_s · (c_ts − C_s) ] / Σ_s W_ts            (2)

Here `c_ts` is the centroid of the overlap `t ∩ s`, `C_s` the centre of the
source cell, and `(∇u)_s` the source field's cell gradient, from the gradient
scheme selected for the source mesh.

**Properties.**
- **Exact for linear fields if the gradient is exact.** For `u(x) = a + g·x`,
  the cell average `u_s` equals `u(C_s)`, and `u_s + g·(c_ts − C_s)` is the
  exact average of `u` over the overlap. Formula (2) then returns the exact
  average over `t`.
- **Conservative for any gradient.** Multiplying (2) by `V_t` and summing over
  `t` gives `Σ_s V_s u_s + Σ_s (∇u)_s · Σ_t W_ts (c_ts − C_s)`. The inner sum
  is `V_s` times (the centroid of the union of `s`'s overlaps − `C_s`), and it
  vanishes when every overlap is kept, because that union is then `s`
  itself and `C_s` is its centroid.
  Conservation therefore holds whatever gradient is used, including a limited
  one, provided the cell centre is the cell's true centroid. That is so for
  cells with planar faces, which all the meshes here have.
- **Not bounded.** Formula (2) is no longer a convex combination of source
  values. Near a steep change or an extremum it can overshoot the range of
  `u`.

### 3.4 The two gradients

**`Gauss linear`** (the "corrected" rows). The Green–Gauss gradient with
linearly interpolated face values:

    (∇u)_P = (1/V_P) Σ_f S_f u_f                                          (3)

`S_f` is the face area vector and `u_f` the value interpolated linearly to the
face. On a boundary face `u_f` is the wall value, which is why the wall
treatment matters (§3.5). (3) is exact for linear fields on uniform hexahedral
meshes, given exact wall values. On a skewed mesh it is not: the face value
is interpolated to the point where the line between the two cell centres
crosses the face, not to the face centre.

**`cellLimited Gauss linear 1`** (the "limited" rows). The gradient (3) is
scaled by one factor `ψ_P ∈ [0, 1]` per cell, taking the smallest of the
face ratios below (the "minmod" choice):

    ψ_P = min over the faces f of P of  min(1, r_f),
    r_f = (u_max − u_P)/e_f  if e_f > 0,   (u_min − u_P)/e_f  if e_f < 0,
    e_f = (∇u)_P · (x_f − C_P),

Here `u_max` and `u_min` are the largest and smallest of `u_P`, its face
neighbours' values and its boundary face values, and `x_f` is the face centre.
Faces with `|e_f| ≤ 10⁻¹⁵` are skipped.
The limited gradient keeps the linear reconstruction within the neighbour
range **at the face centres**. Two consequences:

- At a strict local extremum `ψ_P = 0`, so the map falls back to first order
  there and flattens peaks. The same happens in a wall cell where a field is
  extremal, if the wall value equals the cell value (`zeroGradient`, §3.5):
  on the linear profile the two corner cells holding its maximum and minimum
  then use first order.
- The overlap centroids `c_ts` used in (2) are not face centres. So the
  reconstruction can still leave the neighbour range at a centroid, and the
  limited map reduces overshoot without removing it.

### 3.5 Boundary values: `faceAreaWeightAMI` and the two wall treatments

ESI's `mapFieldsPar` maps the cell values by (1) or (2). It then maps each
boundary patch separately, by a face-to-face map that ESI calls
`faceAreaWeightAMI` ("area-weighted arbitrary mesh interface"). The value on a
target wall face is

    w_f = Σ_j a_fj w_j / |f|                                               (4)

where `a_fj` is the overlap area between target face `f` and source wall face
`j`, and `|f|` is the area of `f`. This is formula (1) in one dimension lower.
It is first order.

Under either treatment the front and back planes (§4.1) are treated like
the walls. The cell map (1) never reads boundary values. The corrected map (2) reads them
only through the gradient (3). So the boundary map matters only for the
corrected and limited maps, and only through the wall treatment:

- **`zeroGradient` walls.** The wall value equals the adjacent cell value
  whenever the field is read. Whatever (4) wrote is discarded at the next map.
  In a wall cell, (3) then sees a wall value equal to the cell value, so the
  wall-normal gradient there is about half the true one.
- **`calculated` walls.** The wall value is whatever was last written. At the
  start it is the exact face average of the profile. After that, (4) carries
  it from map to map, and it is never re-coupled to the interior. In a wall
  cell, (3) sees an accurate wall value at the first map. After many cycles it
  sees a value that the first-order boundary map has itself smeared.

dev's map has no boundary treatment of this kind: `fvMeshToFvMesh` maps the
cell values only (formula (1)), and the written boundary values are not read.

### 3.6 dev `nearest`

Each target cell takes the value of one source cell. Each source cell first
picks the target cell whose centre is nearest its own. A target picked by
several sources keeps the closest one, and a target picked by none takes the
nearest source. There is no averaging. The result is bounded but not conservative, and
its one-map error is larger than first order's. It is shown for reference and
is not ranked.

### 3.7 The variants

| row label | code | method | gradient | walls | measured here |
|---|---|---|---|---|---|
| dev intersection | dev | `intersection` (1) | — | not read | yes, by the tutorials |
| dev nearest | dev | `nearest` | — | not read | yes, by the tutorials |
| ESI corrected, zeroGradient walls | ESI v2206 | `correctedCellVolumeWeight` (2) | `Gauss linear` | `zeroGradient` | reference values |
| ESI corrected, calculated walls | ESI v2206 | `correctedCellVolumeWeight` (2) | `Gauss linear` | `calculated` | reference values |
| ESI limited, zeroGradient walls | ESI v2206 | `correctedCellVolumeWeight` (2) | `cellLimited Gauss linear 1` | `zeroGradient` | reference values |
| ESI limited, calculated walls | ESI v2206 | `correctedCellVolumeWeight` (2) | `cellLimited Gauss linear 1` | `calculated` | reference values |
| (no row) | ESI v2206 | `cellVolumeWeight` (1) | — | `zeroGradient` and `calculated` | reference: identical to dev intersection to round-off (§6) |

The dev maps are run by `cyclicRemap`, which calls dev's mesh-to-mesh mapping
class `fvMeshToFvMesh`. The ESI reference values were produced with ESI
OpenFOAM v2206 (library unmodified), through `mapFieldsPar` with `-consistent`,
`-patchMapMethod faceAreaWeightAMI` and no `-subtract`, started from the same
cycle-0 field as dev, with the target field deleted before every map so that no
previous target value entered. Stock `mapFieldsPar` does not read the meshes'
`fvSchemes`, so the gradient scheme could not be selected; a copy of the
utility that reads them when they are present was used, and its first-order
results were checked to be bitwise identical to stock `mapFieldsPar`'s over two
cycles on the 60²/93² pair. The ESI runs are not part of this repository, and
nothing here needs ESI OpenFOAM.

---

## 4. The tests

### 4.1 Domain and meshes

The domain is the slab `[−½, ½] × [−½, ½] × [0, 0.01]`, meshed with one cell
layer. Every profile is independent of `z`, so the test is two-dimensional.
The walls are the four sides. The front and back planes are an ordinary
patch, not `empty`.

| mesh (region) | cells | cell type | in-plane spacing h | quality |
|---|---|---|---|---|
| 60² (`hex60`) | 3 600 | uniform hexahedra | 1/60 = 0.0167 | orthogonal |
| 93² (`hex93`) | 8 649 | uniform hexahedra | 1/93 = 0.0108 | orthogonal |
| 120² (`hex120`) | 14 400 | uniform hexahedra | 1/120 = 0.00833 | orthogonal |
| 113² (`hex113`, control) | 12 769 | uniform hexahedra | 1/113 = 0.00885 | orthogonal |
| polygonal (`poly`) | 12 625 | prisms: 6 696 with quadrilateral and 5 929 with octagonal base | 0.00890 | non-orthogonality up to 35.5° (interior) and 38.4° (boundary); skewness 0.252; planar faces |

*Non-orthogonality* of a face is the angle between its normal and the line
joining the centres of the two cells it separates. *Skewness* is the distance
between the face centre and the point where that line crosses the face,
divided by the distance between the two centres. Both are zero on the
Cartesian meshes. The in-plane spacing `h` is the square root of the mean
cell area in the `(x, y)` plane.

The polygonal mesh was made with cfMesh (`pMesh`, ESI v2206) on a thicker box.
Its bottom boundary was then extruded into one layer of the slab's
thickness, with a cell-count target of 12 000–14 000. The control mesh's
resolution was chosen to match the polygonal mesh's (`h` 0.00885 against
0.00890). Its 113 cells per side share no factor with 60, so its interior
faces never coincide with the 60² mesh's.
**Caveat.** More than half of the polygonal mesh's base faces are
quadrilaterals, arranged in a square–octagon tiling, although a distorted
one (the non-orthogonality and skewness above). A different polyhedral mesh
could behave differently.

### 4.2 Mesh pairs

An order `A→B` means the cycle `A → B → A`, so the round-trip error is
measured on `A`. Each tutorial runs both orders of its pair.

| class (tutorial) | orders | what it tests |
|---|---|---|
| nested (`nestedPair`) | 60→120, 120→60 | every 120² cell lies in exactly one 60² cell. Coarse→fine→coarse is the identity for every method here; only one direction of each map has an error |
| non-nested (`nonNestedPair`) | 60→93, 93→60 | two Cartesian meshes whose interior faces coincide only on the planes `x, y = ±1/6` (60 and 93 share the factor 3): the generic case |
| polygonal (`polygonalPair`) | hex→poly, poly→hex (hex = 60²) | an unstructured polygonal mesh of the kind general-purpose meshers produce, on which the Gauss gradient is no longer exact for linear fields |
| control (`controlPair`) | hex→hexC, hexC→hex (hexC = 113²) | a hexahedral pair of the same nominal resolution as the polygonal pair, to separate the effect of the cell shape from that of resolution |

### 4.3 Profiles

`r` is the distance from the slab's axis in the `(x, y)` plane.

| profile | formula | range `[f_lo, f_hi]` | what it tests |
|---|---|---|---|
| constant | `2` | `[2, 2]` | constants preserved (§7.5) |
| linear | `1 + 2x + 3y` | `[−1.5, 3.5]` | exactness for linear fields; non-zero gradient at every wall |
| narrow hill | `½(1 + cos(π·min(r, R)/R))`, `R = 0.35` | `[0, 1]` | a smooth peak that never touches a wall |
| wide hill | `1 + (1 + cos(π·min(r, R)/R))`, `R = √½` | `[1, 3]` | a smooth field that varies along every wall |
| disc | 1 inside the circle of radius 0.3 about `(0.05, −0.03)`, 0 outside | `[0, 1]` | a discontinuity, the shape of a phase-fraction field |

The hills are the cosine bell of LeVeque (1996, *SIAM J. Numer. Anal.* 33,
627–665, eq. 9.4) with a base and an amplitude. The hill and disc are smooth
only to first derivative and not at all, respectively, which is why they are
the demanding cases.

### 4.4 Initial field and reference

The starting field on `A` is the **cell average** of the profile, not its
value at the cell centre. It is computed by quadrature: each cell is split
into tetrahedra, each tetrahedron is subdivided twice into 64, and each is
integrated by a 4-point rule exact for polynomials of degree 2. The
reference on each mesh is the cell average on that mesh, computed the same
way. So an error is a property of the map, not of a point-sampling
convention, apart from the quadrature's own error. The application reports it
in each table's header (`quadratureDefect`: the change when one more
subdivision is used). It is at most about 1e-11 for the linear profile and the
wide hill, 2.8e-8 for the narrow hill, and up to 1.1e-2 in a cell cut by the
disc's edge. So the disc's one-map Linf columns carry a reference error of
order 1e-2, and its L1 columns one of about 5e-5 (§7.1).

### 4.5 The cycle

With `u⁰` the initial field on `A`, for `k = 1 … 250`:

    v^k = map A→B of u^(k−1)        (on B)
    u^k = map B→A of v^k            (on A)

So 250 cycles are 500 maps. The ESI maps started from the dev application's
own cycle-0 field, byte for byte, so both codes mapped the identical field.

---

## 5. What is measured

### 5.1 Error norms

On a mesh with cell volumes `V` and an error `e` (a field minus the exact cell
averages on the same mesh):

    L1(e)   = Σ V |e| / Σ V                  (mean absolute error)
    Linf(e) = max |e|                         (peak error)

Both are absolute, in the profile's units. The profiles' ranges are 5
(linear), 1 (narrow hill, disc) and 2 (wide hill). Every global sum is
compensated, so the summation itself adds no measurable error.

A **test sheet** is one order (§4.2) and one non-constant profile: 8 orders ×
4 profiles, 32 in all. `report/appendix-sheets.md` gives each sheet in
full.

| measure | definition | what it shows |
|---|---|---|
| **one map** | error of `v¹` on `B` | what a solver sees at a single mesh change |
| **one round trip** | error of `u¹` on `A` | one cycle |
| **250 round trips** | error of `u²⁵⁰` on `A` | the accumulated error of repeated remapping |
| **gain** | `e_intersection / e_method` at 250 round trips, in L1 and in Linf | how many times more accurate than first order; above 1 is better |
| **growth** | `L1(u²⁵⁰) / L1(u¹)` | about 1: the error saturates after one cycle; large: every cycle adds error |

### 5.2 Conservation

    relative drift = max over A and B of | Σ V u^k − Σ V u⁰ | / Σ V |u⁰|   at k = 250

i.e. the change of the field's integral relative to its size, after 250
cycles, on whichever mesh is worse.

### 5.3 Overshoot

    overshoot = max( max u − f_hi ,  f_lo − min u ,  0 ) / (f_hi − f_lo) × 100 %

It is taken over both meshes and every half-cycle up to 250. It is measured
against the **profile's** range, not the range of the initial cell averages.
A finer mesh legitimately has cell averages closer to the profile's extremes.

### 5.4 Round-off floor, and the polygonal pair's slivers

**Floor.** A value below `φ_k = 2k × 10⁻¹² × max|u⁰|` is round-off, not error.
Here `k` is 1 for the one-map and one-round-trip columns and 250 for the
250-round-trip column. Such values are printed **≈0**. A gain or growth whose
numerator or denominator is ≈0 is printed **–**.

**Slivers.** On the polygonal pair, in the hexahedra→polygonal direction,
60 overlaps fall below the `10⁻⁶` keep threshold of §3.2, in both codes.
Their total area is 3.4e-9 of the unit square, at most 7.3e-6 of any one
polygonal cell. Dropping them costs every conservative map a drift of
2e-9 to 5e-8 on that pair's non-linear profiles, the values in §7.3, and
none on the linear profile. The dev application accepts this as a covered
fraction of a target cell of at least `1 − 3.9e-5` (the `coverageTolerance` of
the polygonal runs).
The same threshold in ESI's boundary map leaves 120 front/back faces of the
polygonal mesh (60 on each plane, under the same 60 cells) with weights that
sum to less than 1, the lowest 0.9999927. Those face values do not reach the
corrected map: on a one-layer mesh the gradient's `z` component is zero and
every overlap centroid lies at its cell's mid-plane. They can reach the
limited map, through the limiter's neighbour range. Under `zeroGradient`
walls the short weights have no effect at all, since the face values are
reset from the cells. The **†** marks the ESI `calculated`-wall rows of the two
polygonal orders, where these face values are kept. It marks the order, not
a measured effect.

### 5.5 Cost

The dev application times, on the master process, the construction of each of
the two mappers (`A→B` and `B→A`: this is where the overlaps are computed) and
all `2 × 250` maps of the five profiles, without the diagnostics and the
output (`timing.dat`). A mapper is built once and applies its weights to any
number of fields. The ESI utility `mapFieldsPar` is a program started once per
map: each call reads both meshes and the fields, computes the weights, maps and
writes. The reference gives the wall-clock seconds per call, taken from runs
of up to eight processes at a time on a shared machine. **The two cost
measures are therefore not like for like**, and the ESI figures are indicative
(§8).

---

## 6. Result 1 — ESI `cellVolumeWeight` is dev `intersection`

When the reference values were produced, ESI's `cellVolumeWeight` was run
alongside the corrected and limited maps on the same cycle-0 fields, and its
fields were compared with dev `intersection`'s. Largest absolute difference,
over every written cycle (0, 1, 2, 10, 50, 100, 250), both meshes and the four
non-constant profiles:

| order | class | `zeroGradient` walls | `calculated` walls |
|---|---|---|---|
| 60→120 | nested | 2.59e-13 | 1.02e-14 |
| 120→60 | nested | 2.58e-13 | 9.77e-15 |
| 60→93 | non-nested | 3.18e-14 | 1.37e-14 |
| 93→60 | non-nested | 2.98e-14 | 1.39e-14 |
| hex→poly | polygonal | 2.71e-14 | 9.66e-15 |
| poly→hex | polygonal | 2.49e-14 | not run |
| hex→hexC | control | 2.66e-14 | not run |
| hexC→hex | control | 2.53e-14 | not run |

The differences are at round-off level, against field values of order 1 to
3.5, and at least 10⁴ times smaller than any difference between two methods
that the three-digit tables of §7 can show (the smallest is 1e-8). The largest
(2.6e-13) occur on the nested orders; spread over 250 cycles they amount to
about 1e-15 per cycle. Why the `zeroGradient` series differ more than the
`calculated` ones was not traced. In every comparison, including the constant
profile, the difference stayed within its round-off tolerance. On the
polygonal mesh the two codes' cell volumes also agree to
`|V_ESI/V_dev − 1| ≤ 3.3e-14`.

**Conclusion.** Every conclusion below about dev `intersection` holds unchanged
for ESI `cellVolumeWeight`, and the tables show one row for both. This
comparison is a reference result; it is not repeated by the tutorials, which
run dev only.

---

## 7. Result 2 — accuracy, conservation and overshoot, per mesh class

Each class has four tables: L1 error after one map, L1 and Linf errors after
250 round trips, the gain over first order, and the costs (overshoot and
conservation). Columns are profile and order. The dev rows are measured by the
tutorial of the class; the ESI rows are the reference values. Appendix A has
the complete sheet for every order and profile, with every column of §5.


### 7.1 Nested Cartesian pair (60², 120²)

(tutorial `nestedPair`)

**One map, L1 error on B**

| method | linear, hex60→hex120 | linear, hex120→hex60 | narrow hill, hex60→hex120 | narrow hill, hex120→hex60 | wide hill, hex60→hex120 | wide hill, hex120→hex60 | disc, hex60→hex120 | disc, hex120→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 1.25e-2 | ≈0 | 4.12e-3 | 2.19e-10 | 1.33e-2 | ≈0 | 7.24e-3 | 5.37e-5 |
| dev nearest | 1.25e-2 | 1.30e-2 | 4.12e-3 | 4.31e-3 | 1.33e-2 | 1.42e-2 | 7.24e-3 | 7.69e-3 |
| ESI corrected, zeroGradient walls | 3.43e-4 | ≈0 | 8.11e-5 | 2.19e-10 | 3.83e-4 | ≈0 | 7.57e-3 | 5.37e-5 |
| ESI corrected, calculated walls | ≈0 | ≈0 | 8.11e-5 | 2.19e-10 | 8.66e-5 | ≈0 | 7.57e-3 | 5.37e-5 |
| ESI limited, zeroGradient walls | 3.46e-4 | ≈0 | 7.78e-5 | 2.19e-10 | 4.41e-4 | ≈0 | 4.56e-3 | 5.37e-5 |
| ESI limited, calculated walls | ≈0 | ≈0 | 7.78e-5 | 2.19e-10 | 8.83e-5 | ≈0 | 4.56e-3 | 5.37e-5 |

**250 round trips, L1 error on A**

| method | linear, hex60→hex120 | linear, hex120→hex60 | narrow hill, hex60→hex120 | narrow hill, hex120→hex60 | wide hill, hex60→hex120 | wide hill, hex120→hex60 | disc, hex60→hex120 | disc, hex120→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | ≈0 | 1.25e-2 | ≈0 | 4.12e-3 | ≈0 | 1.33e-2 | ≈0 | 7.24e-3 |
| dev nearest | ≈0 | 1.69e-2 | ≈0 | 5.07e-3 | ≈0 | 1.67e-2 | ≈0 | 8.25e-3 |
| ESI corrected, zeroGradient walls | ≈0 | 3.43e-4 | ≈0 | 8.11e-5 | ≈0 | 3.83e-4 | ≈0 | 7.57e-3 |
| ESI corrected, calculated walls | ≈0 | ≈0 | ≈0 | 8.11e-5 | ≈0 | 8.66e-5 | ≈0 | 7.57e-3 |
| ESI limited, zeroGradient walls | ≈0 | 3.46e-4 | ≈0 | 7.78e-5 | ≈0 | 4.41e-4 | ≈0 | 4.56e-3 |
| ESI limited, calculated walls | ≈0 | ≈0 | ≈0 | 7.78e-5 | ≈0 | 8.83e-5 | ≈0 | 4.56e-3 |

**250 round trips, Linf error on A**

| method | linear, hex60→hex120 | linear, hex120→hex60 | narrow hill, hex60→hex120 | narrow hill, hex120→hex60 | wide hill, hex60→hex120 | wide hill, hex120→hex60 | disc, hex60→hex120 | disc, hex120→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | ≈0 | 2.08e-2 | ≈0 | 2.66e-2 | ≈0 | 2.63e-2 | ≈0 | 5.94e-1 |
| dev nearest | ≈0 | 4.17e-2 | ≈0 | 5.28e-2 | ≈0 | 5.23e-2 | ≈0 | 1.00 |
| ESI corrected, zeroGradient walls | ≈0 | 1.04e-2 | ≈0 | 5.91e-4 | ≈0 | 7.38e-3 | ≈0 | 3.52e-1 |
| ESI corrected, calculated walls | ≈0 | ≈0 | ≈0 | 5.91e-4 | ≈0 | 3.90e-4 | ≈0 | 3.52e-1 |
| ESI limited, zeroGradient walls | ≈0 | 2.08e-2 | ≈0 | 2.79e-3 | ≈0 | 1.43e-2 | ≈0 | 3.52e-1 |
| ESI limited, calculated walls | ≈0 | ≈0 | ≈0 | 2.79e-3 | ≈0 | 1.37e-3 | ≈0 | 3.52e-1 |

**Gain of 250-round-trip L1 error over first order**

| method | linear, hex60→hex120 | linear, hex120→hex60 | narrow hill, hex60→hex120 | narrow hill, hex120→hex60 | wide hill, hex60→hex120 | wide hill, hex120→hex60 | disc, hex60→hex120 | disc, hex120→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | – | 1 | – | 1 | – | 1 | – | 1 |
| dev nearest | – | 0.738 | – | 0.813 | – | 0.794 | – | 0.877 |
| ESI corrected, zeroGradient walls | – | 36.5 | – | 50.9 | – | 34.6 | – | 0.956 |
| ESI corrected, calculated walls | – | – | – | 50.9 | – | 153 | – | 0.956 |
| ESI limited, zeroGradient walls | – | 36.1 | – | 53 | – | 30.1 | – | 1.59 |
| ESI limited, calculated walls | – | – | – | 53 | – | 150 | – | 1.59 |

**Costs: overshoot (% of range) and worst relative drift of the integral**

| method | overshoot, disc | overshoot, smooth profiles, worst | conservation drift, worst |
|---|---|---|---|
| dev intersection | 0 (hex60→hex120) / 0 (hex120→hex60) | 0 (wide hill, hex60→hex120) | 3.68e-16 (wide hill, hex60→hex120) |
| dev nearest | 0 (hex60→hex120) / 0 (hex120→hex60) | 0 (wide hill, hex60→hex120) | 3.89e-3 (disc, hex120→hex60) |
| ESI corrected, zeroGradient walls | 14.8 (hex60→hex120) / 14.7 (hex120→hex60) | 0.059 (narrow hill, hex60→hex120) | 1.01e-13 (narrow hill, hex60→hex120) |
| ESI corrected, calculated walls | 14.8 (hex60→hex120) / 14.7 (hex120→hex60) | 0.059 (narrow hill, hex60→hex120) | 1.01e-13 (narrow hill, hex60→hex120) |
| ESI limited, zeroGradient walls | ≈0 (hex60→hex120) / ≈0 (hex120→hex60) | 0 (wide hill, hex60→hex120) | 9.99e-14 (narrow hill, hex60→hex120) |
| ESI limited, calculated walls | 1e-10 (hex60→hex120) / 1e-10 (hex120→hex60) | 0 (wide hill, hex60→hex120) | 1.00e-13 (narrow hill, hex120→hex60) |

**Reading.**
- On the nested pair, coarse→fine→coarse returns the starting field for
  every method, `nearest` included. A fine cell's overlap with a coarse cell is
  the whole fine cell, so formula (2) averages the reconstruction back to the
  coarse value. Hence the 60→120 round-trip columns are ≈0.
- Fine→coarse alone is also exact for every conservative method. Every overlap
  is a whole fine cell, whose centroid is its centre, so the correction in (2)
  vanishes. The non-zero 120→60 one-map values of the hill and the disc are
  identical in every conservative row. They are the quadrature error of the
  reference averages, not a map error.
- So the comparison lives in two places:
  - the **60→120 one map**, where the corrected maps beat first order 30–150
    fold on the smooth profiles (and are exact for the linear one with
    `calculated` walls);
  - the **120→60 round trip**, i.e. fine→coarse→fine. It is idempotent:
    the error is fixed after the first cycle (growth 1). The gains are
    30–153 in L1 on the smooth profiles.
- **On the disc the unlimited map is slightly worse than first order in L1**
  (7.57e-3 against 7.24e-3; gain 0.956). The limited map is the best there
  (4.56e-3).
- The limited map overshoots the disc by about 1e-10 % on this pair
  (1e-12 in absolute terms): negligible, though above the round-off floor
  with `calculated` walls. The unlimited one overshoots the disc by
  14.7–14.8 %.
- With `zeroGradient` walls the limited map's one-map Linf on the linear
  profile equals first order's (2.08e-2): its two extremal corner cells fall
  back to first order (§3.4).
- **dev `nearest`** equals first order on 60→120 to the printed digits, and
  its round trip returns the start. On 120→60 it picks one of the four fine
  cells instead of averaging them: the one-map L1 error is 1.30e-2 (linear)
  against first order's ≈0, and the round-trip error 1.69e-2 against 1.25e-2
  (gain 0.74–0.88, a worse map). Like first order's it is fixed after the first
  cycle (growth 1). It does not conserve (drift up to 3.9e-3, disc).


### 7.2 Non-nested Cartesian pair (60², 93²)

(tutorial `nonNestedPair`)

**One map, L1 error on B**

| method | linear, hex60→hex93 | linear, hex93→hex60 | narrow hill, hex60→hex93 | narrow hill, hex93→hex60 | wide hill, hex60→hex93 | wide hill, hex93→hex60 | disc, hex60→hex93 | disc, hex93→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 5.11e-3 | 1.49e-3 | 1.63e-3 | 4.75e-4 | 5.17e-3 | 1.51e-3 | 6.72e-3 | 2.58e-3 |
| dev nearest | 1.44e-2 | 9.25e-3 | 4.44e-3 | 2.90e-3 | 1.45e-2 | 9.37e-3 | 8.34e-3 | 5.17e-3 |
| ESI corrected, zeroGradient walls | 3.12e-4 | ≈0 | 4.92e-5 | 9.04e-6 | 3.30e-4 | 9.11e-6 | 6.67e-3 | 1.84e-3 |
| ESI corrected, calculated walls | ≈0 | ≈0 | 4.92e-5 | 9.04e-6 | 5.05e-5 | 9.11e-6 | 6.67e-3 | 1.84e-3 |
| ESI limited, zeroGradient walls | 3.16e-4 | ≈0 | 5.02e-5 | 8.72e-6 | 3.83e-4 | 9.61e-6 | 4.32e-3 | 1.51e-3 |
| ESI limited, calculated walls | ≈0 | ≈0 | 5.02e-5 | 8.72e-6 | 5.46e-5 | 9.12e-6 | 4.32e-3 | 1.51e-3 |

**250 round trips, L1 error on A**

| method | linear, hex60→hex93 | linear, hex93→hex60 | narrow hill, hex60→hex93 | narrow hill, hex93→hex60 | wide hill, hex60→hex93 | wide hill, hex93→hex60 | disc, hex60→hex93 | disc, hex93→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 1.16e-1 | 1.16e-1 | 4.49e-2 | 4.50e-2 | 1.21e-1 | 1.21e-1 | 1.28e-1 | 1.30e-1 |
| dev nearest | ≈0 | 1.64e-2 | ≈0 | 4.78e-3 | ≈0 | 1.57e-2 | ≈0 | 8.61e-3 |
| ESI corrected, zeroGradient walls | 4.30e-3 | 4.34e-3 | 1.13e-3 | 1.14e-3 | 4.39e-3 | 4.43e-3 | 4.04e-2 | 4.26e-2 |
| ESI corrected, calculated walls | 5.46e-3 | 5.60e-3 | 1.13e-3 | 1.14e-3 | 2.47e-3 | 2.54e-3 | 4.03e-2 | 4.25e-2 |
| ESI limited, zeroGradient walls | 4.33e-3 | 4.37e-3 | 6.19e-4 | 6.25e-4 | 4.48e-3 | 4.52e-3 | 3.15e-2 | 3.34e-2 |
| ESI limited, calculated walls | 5.35e-3 | 5.50e-3 | 6.20e-4 | 6.25e-4 | 2.42e-3 | 2.48e-3 | 3.15e-2 | 3.33e-2 |

**250 round trips, Linf error on A**

| method | linear, hex60→hex93 | linear, hex93→hex60 | narrow hill, hex60→hex93 | narrow hill, hex93→hex60 | wide hill, hex60→hex93 | wide hill, hex93→hex60 | disc, hex60→hex93 | disc, hex93→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 4.03e-1 | 4.17e-1 | 3.73e-1 | 3.89e-1 | 5.06e-1 | 5.22e-1 | 9.19e-1 | 9.19e-1 |
| dev nearest | ≈0 | 5.38e-2 | ≈0 | 6.82e-2 | ≈0 | 6.75e-2 | ≈0 | 1.00 |
| ESI corrected, zeroGradient walls | 5.82e-2 | 7.00e-2 | 6.40e-3 | 6.52e-3 | 4.20e-2 | 5.04e-2 | 4.04e-1 | 4.39e-1 |
| ESI corrected, calculated walls | 1.52e-1 | 1.81e-1 | 6.40e-3 | 6.52e-3 | 4.55e-2 | 5.82e-2 | 4.04e-1 | 4.39e-1 |
| ESI limited, zeroGradient walls | 8.06e-2 | 9.52e-2 | 1.41e-2 | 1.74e-2 | 4.62e-2 | 5.57e-2 | 4.47e-1 | 4.99e-1 |
| ESI limited, calculated walls | 1.28e-1 | 1.56e-1 | 1.41e-2 | 1.74e-2 | 4.55e-2 | 5.82e-2 | 4.47e-1 | 4.99e-1 |

**Gain of 250-round-trip L1 error over first order**

| method | linear, hex60→hex93 | linear, hex93→hex60 | narrow hill, hex60→hex93 | narrow hill, hex93→hex60 | wide hill, hex60→hex93 | wide hill, hex93→hex60 | disc, hex60→hex93 | disc, hex93→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| dev nearest | – | 7.07 | – | 9.42 | – | 7.73 | – | 15 |
| ESI corrected, zeroGradient walls | 26.9 | 26.7 | 39.8 | 39.4 | 27.5 | 27.4 | 3.16 | 3.04 |
| ESI corrected, calculated walls | 21.2 | 20.7 | 39.8 | 39.4 | 48.9 | 47.8 | 3.17 | 3.05 |
| ESI limited, zeroGradient walls | 26.7 | 26.5 | 72.6 | 72.1 | 27 | 26.8 | 4.06 | 3.88 |
| ESI limited, calculated walls | 21.6 | 21.1 | 72.5 | 72 | 49.9 | 48.8 | 4.06 | 3.88 |

**Costs: overshoot (% of range) and worst relative drift of the integral**

| method | overshoot, disc | overshoot, smooth profiles, worst | conservation drift, worst |
|---|---|---|---|
| dev intersection | 0 (hex60→hex93) / 0 (hex93→hex60) | 0 (wide hill, hex93→hex60) | 3.68e-15 (disc, hex60→hex93) |
| dev nearest | 0 (hex60→hex93) / 0 (hex93→hex60) | 0 (wide hill, hex93→hex60) | 4.72e-3 (disc, hex93→hex60) |
| ESI corrected, zeroGradient walls | 10.9 (hex60→hex93) / 10.9 (hex93→hex60) | 0.3 (narrow hill, hex93→hex60) | 3.24e-14 (narrow hill, hex93→hex60) |
| ESI corrected, calculated walls | 10.9 (hex60→hex93) / 10.9 (hex93→hex60) | 0.3 (narrow hill, hex93→hex60) | 3.26e-14 (narrow hill, hex93→hex60) |
| ESI limited, zeroGradient walls | 1.6 (hex60→hex93) / 1.6 (hex93→hex60) | 0.014 (narrow hill, hex93→hex60) | 3.20e-14 (narrow hill, hex93→hex60) |
| ESI limited, calculated walls | 1.6 (hex60→hex93) / 1.6 (hex93→hex60) | 0.014 (narrow hill, hex93→hex60) | 3.20e-14 (narrow hill, hex93→hex60) |

**Reading.**
- This is the generic case: apart from the planes `x, y = ±1/6`, the two
  meshes' faces never coincide, and first order's error grows with every
  cycle (growth 15–31). After 250 round trips first order has an L1 error of
  0.045–0.13. The corrected and limited maps have 0.0006–0.043.
- **A map from a finer uniform hexahedral mesh to the coarser 60² mesh is
  exact for the linear profile under both wall treatments.** This is
  measured (ESI reference): 93→60 here, and likewise 120→60 and 113²→60²
  (§7.4). The reason is derived. Each wall cell of the finer source lies, in
  the wall-normal direction, entirely inside the coarse wall cell, so the
  wall-normal part of the offset in (2) is zero for its overlaps. The wrong
  wall-normal gradient of `zeroGradient` walls therefore never enters, and the
  tangential gradient uses interior faces only and is exact. The polygonal
  mesh is not uniform, and poly→hex is not exact (§7.3).
- **Wall treatment.** For the linear profile, which has a gradient at every
  wall, `calculated` walls make the corrected map exact after one map. After
  250 round trips on this pair the `zeroGradient` rows are better in both
  norms. In Linf:
  - 60→93: 5.82e-2 (zG) against 1.52e-1 (calc);
  - 93→60: 7.00e-2 against 1.81e-1.

  The mechanism, which is an interpretation and was not separately measured:
  under `calculated` walls the wall values are carried by the first-order
  boundary map (4) and smear along the wall, cycle after cycle, so the wall
  cells' gradients drift. The `calculated` rows' growth of 451–469 on 93→60
  linear shows how fast their one-map advantage erodes. The pattern is not
  general. On the wide hill `calculated` walls stay best in L1 on every pair.
  On the polygonal and control pairs they are best in L1 on the linear
  profile too (on the control pair by under 3 %), and only the Linf ranking
  stays with `zeroGradient` (§7.3, §7.4). The interpretation above does not
  explain that difference.
- **Narrow hill and disc** start away from the walls. The two wall
  treatments give identical one-map numbers there, a consistency check on
  the runs. After 250 round trips they differ in the third significant digit
  (for example 6.19e-4 against 6.20e-4), because repeated remapping has
  spread a little of the field to the walls.
- **Limiting** gives the lowest L1 on the narrow hill (6.2e-4 against 1.13e-3
  unlimited) and on the disc. It costs Linf on the narrow hill: 1.41e-2
  against 6.40e-3, because it flattens the peak. It cuts the disc overshoot
  from 10.9 % to 1.6 %.
- **dev `nearest`.** 60→93 is the identity cycle (≈0 after one round trip: every
  value comes back unchanged, which is observed here, not guaranteed). 93→60
  stops changing after one round trip (growth 1): its 250-round-trip L1
  error is 7.1–15 times lower than first order's. One map is worse than first
  order's, by a factor of 1.2–6.2 (L1), and the integral changes by up to
  4.7e-3.


### 7.3 Polygonal pair (60² hexahedra, cfMesh polygonal prisms)

(tutorial `polygonalPair`)

**One map, L1 error on B**

| method | linear, hex60→poly | linear, poly→hex60 | narrow hill, hex60→poly | narrow hill, poly→hex60 | wide hill, hex60→poly | wide hill, poly→hex60 | disc, hex60→poly | disc, poly→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 5.81e-3 | 1.32e-3 | 1.85e-3 | 4.16e-4 | 5.91e-3 | 1.40e-3 | 6.79e-3 | 2.47e-3 |
| dev nearest | 1.42e-2 | 8.23e-3 | 4.52e-3 | 2.47e-3 | 1.43e-2 | 8.29e-3 | 7.59e-3 | 5.94e-3 |
| ESI corrected, zeroGradient walls | 3.36e-4 | 2.01e-5 | 5.65e-5 | 8.10e-6 | 3.54e-4 | 2.51e-5 | 6.88e-3 | 1.71e-3 |
| ESI corrected, calculated walls | 2.76e-11 | 1.98e-5 | 5.65e-5 | 8.10e-6 | 5.89e-5 | 2.51e-5 | 6.88e-3 | 1.71e-3 |
| ESI limited, zeroGradient walls | 3.40e-4 | 2.01e-5 | 5.44e-5 | 7.68e-6 | 4.11e-4 | 2.51e-5 | 4.40e-3 | 1.57e-3 |
| ESI limited, calculated walls | 2.76e-11 | 1.98e-5 | 5.44e-5 | 7.68e-6 | 6.11e-5 | 2.51e-5 | 4.40e-3 | 1.57e-3 |

**250 round trips, L1 error on A**

| method | linear, hex60→poly | linear, poly→hex60 | narrow hill, hex60→poly | narrow hill, poly→hex60 | wide hill, hex60→poly | wide hill, poly→hex60 | disc, hex60→poly | disc, poly→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 5.47e-2 | 5.54e-2 | 4.84e-2 | 4.85e-2 | 1.03e-1 | 1.03e-1 | 1.46e-1 | 1.48e-1 |
| dev nearest | ≈0 | 1.43e-2 | ≈0 | 4.67e-3 | ≈0 | 1.50e-2 | ≈0 | 7.64e-3 |
| ESI corrected, zeroGradient walls | 3.56e-3 | 3.69e-3 | 9.04e-4 | 9.16e-4 | 3.34e-3 | 3.47e-3 | 4.00e-2 | 4.23e-2 |
| ESI corrected, calculated walls | 2.46e-3 | 2.58e-3 | 9.04e-4 | 9.16e-4 | 1.14e-3 | 1.20e-3 | 4.00e-2 | 4.22e-2 |
| ESI limited, zeroGradient walls | 3.60e-3 | 3.73e-3 | 3.26e-4 | 3.35e-4 | 3.46e-3 | 3.58e-3 | 3.19e-2 | 3.39e-2 |
| ESI limited, calculated walls | 2.44e-3 | 2.56e-3 | 3.27e-4 | 3.36e-4 | 1.13e-3 | 1.19e-3 | 3.19e-2 | 3.39e-2 |

**250 round trips, Linf error on A**

| method | linear, hex60→poly | linear, poly→hex60 | narrow hill, hex60→poly | narrow hill, poly→hex60 | wide hill, hex60→poly | wide hill, poly→hex60 | disc, hex60→poly | disc, poly→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 3.75e-1 | 3.93e-1 | 3.55e-1 | 3.57e-1 | 2.58e-1 | 2.76e-1 | 5.83e-1 | 5.98e-1 |
| dev nearest | ≈0 | 4.70e-2 | ≈0 | 5.52e-2 | ≈0 | 5.57e-2 | ≈0 | 1.00 |
| ESI corrected, zeroGradient walls | 5.07e-2 | 6.44e-2 | 4.82e-3 | 5.22e-3 | 3.56e-2 | 4.78e-2 | 4.15e-1 | 4.86e-1 |
| ESI corrected, calculated walls | 9.15e-2 | 1.22e-1 | 4.82e-3 | 5.22e-3 | 1.69e-2 | 2.13e-2 | 4.15e-1 | 4.86e-1 |
| ESI limited, zeroGradient walls | 7.98e-2 | 9.73e-2 | 1.52e-2 | 1.85e-2 | 4.13e-2 | 5.53e-2 | 4.13e-1 | 4.85e-1 |
| ESI limited, calculated walls | 9.07e-2 | 1.14e-1 | 1.52e-2 | 1.85e-2 | 1.66e-2 | 2.08e-2 | 4.13e-1 | 4.85e-1 |

**Gain of 250-round-trip L1 error over first order**

| method | linear, hex60→poly | linear, poly→hex60 | narrow hill, hex60→poly | narrow hill, poly→hex60 | wide hill, hex60→poly | wide hill, poly→hex60 | disc, hex60→poly | disc, poly→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| dev nearest | – | 3.88 | – | 10.4 | – | 6.91 | – | 19.4 |
| ESI corrected, zeroGradient walls | 15.4 | 15 | 53.5 | 52.9 | 30.9 | 29.8 | 3.65 | 3.51 |
| ESI corrected, calculated walls | 22.3 | 21.5 | 53.5 | 52.9 | 90.5 | 85.9 | 3.66 | 3.51 |
| ESI limited, zeroGradient walls | 15.2 | 14.8 | 149 | 145 | 29.8 | 28.8 | 4.59 | 4.38 |
| ESI limited, calculated walls | 22.4 | 21.6 | 148 | 144 | 91.1 | 87.1 | 4.59 | 4.38 |

**Costs: overshoot (% of range) and worst relative drift of the integral**

| method | overshoot, disc | overshoot, smooth profiles, worst | conservation drift, worst |
|---|---|---|---|
| dev intersection | 0 (hex60→poly) / 0 (poly→hex60) | 0 (wide hill, poly→hex60) | 4.89e-8 (narrow hill, poly→hex60) |
| dev nearest | 0 (hex60→poly) / 0 (poly→hex60) | 0 (wide hill, poly→hex60) | 1.12e-2 (narrow hill, poly→hex60) |
| ESI corrected, zeroGradient walls | 16.2 (hex60→poly) / 14.2 (poly→hex60) | 0.38 (narrow hill, poly→hex60) | 3.60e-9 (narrow hill, poly→hex60) |
| ESI corrected, calculated walls | 16.2 (hex60→poly) / 14.2 (poly→hex60) | 0.38 (narrow hill, poly→hex60) | 3.60e-9 (narrow hill, poly→hex60) |
| ESI limited, zeroGradient walls | 5.2 (hex60→poly) / 5.4 (poly→hex60) | 0.026 (narrow hill, poly→hex60) | 4.04e-9 (narrow hill, poly→hex60) |
| ESI limited, calculated walls | 5.2 (hex60→poly) / 5.4 (poly→hex60) | 0.027 (narrow hill, poly→hex60) | 4.04e-9 (narrow hill, poly→hex60) |

† ESI's boundary-map weights sum to slightly less than 1 on 60 front/back faces
of the polygonal mesh (§5.4). This affects the ESI `calculated`-wall rows only;
it does not affect the corrected map and can affect the limited one only
through its neighbour range.

**Reading.**
- **The correction keeps its advantage on the polygonal mesh.** The L1 gains at
  250 round trips are:
  - linear: 15–22;
  - narrow hill: 53 unlimited, 144–149 limited;
  - wide hill: 29–91;
  - disc: 3.5–4.6.

  Against the hexahedral control (§7.4), the hill and disc gains are as large
  or larger. The linear gains are smaller (15–22 against 23–25), because
  Gauss linear is no longer exact on the polygonal mesh.
- **Hex→poly against poly→hex.** From the hexahedral mesh, Gauss linear is
  exact for a linear field. So with `calculated` walls one map hex→poly is
  exact except in the cells that lost a sliver (§5.4). There the kept
  weights are renormalised without the dropped overlap, and the error
  reaches 8.0e-8 (Linf), with an L1 of 2.76e-11. From the polygonal mesh the
  gradient is not exact, so one map poly→hex has an L1 error of 1.98e-5.
  Still, that is 67 times below first order's (1.32e-3).
- **Conservation.** Every conservative map's drift is at the level the
  dropped slivers predict (§5.4): dev `intersection` 1.7e-8 to 4.9e-8 on the
  non-linear profiles, the ESI corrected and limited maps 2e-9 to 4e-9. On the
  linear profile all of them stay at round-off (at most 6.3e-15); why the
  slivers cost nothing there was not investigated.
- **dev `nearest`.**
  - One map has 1.1–6.2 times first order's L1 error (median about 2.4).
  - It does not conserve: the integral changes by up to 1.1e-2.
  - Its 250-round-trip columns on hex→poly are exactly 0. That is not
    accuracy: here every hexahedron's value came back to it unchanged, so
    the cycle was the identity. (This follows from the selection rule of
    §3.6 when each hexahedron's chosen polygonal cell picks it back. That is
    observed here and not guaranteed in general.)
  - On poly→hex its error stops growing after one round trip (growth 1).
    After 250 round trips it is 3.9–19 times lower in L1 than first order's,
    whose error keeps growing. That advantage is paid for in conservation
    (up to 1.1 % of the integral) and in one-map accuracy.


### 7.4 Control pair (60² and 113² hexahedra)

(tutorial `controlPair`)

**One map, L1 error on B**

| method | linear, hex60→hex113 | linear, hex113→hex60 | narrow hill, hex60→hex113 | narrow hill, hex113→hex60 | wide hill, hex60→hex113 | wide hill, hex113→hex60 | disc, hex60→hex113 | disc, hex113→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 6.73e-3 | 4.18e-4 | 2.12e-3 | 1.64e-4 | 6.79e-3 | 4.42e-4 | 7.23e-3 | 1.74e-3 |
| dev nearest | 1.44e-2 | 7.62e-3 | 4.47e-3 | 2.36e-3 | 1.45e-2 | 7.69e-3 | 8.14e-3 | 5.10e-3 |
| ESI corrected, zeroGradient walls | 3.41e-4 | ≈0 | 6.82e-5 | 2.16e-6 | 3.73e-4 | 1.87e-6 | 7.45e-3 | 1.11e-3 |
| ESI corrected, calculated walls | ≈0 | ≈0 | 6.82e-5 | 2.16e-6 | 7.29e-5 | 1.87e-6 | 7.45e-3 | 1.11e-3 |
| ESI limited, zeroGradient walls | 3.44e-4 | ≈0 | 7.12e-5 | 2.04e-6 | 4.30e-4 | 2.08e-6 | 4.74e-3 | 1.01e-3 |
| ESI limited, calculated walls | ≈0 | ≈0 | 7.12e-5 | 2.04e-6 | 7.53e-5 | 1.87e-6 | 4.74e-3 | 1.01e-3 |

**250 round trips, L1 error on A**

| method | linear, hex60→hex113 | linear, hex113→hex60 | narrow hill, hex60→hex113 | narrow hill, hex113→hex60 | wide hill, hex60→hex113 | wide hill, hex113→hex60 | disc, hex60→hex113 | disc, hex113→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 7.70e-2 | 7.75e-2 | 3.87e-2 | 3.88e-2 | 9.80e-2 | 9.86e-2 | 1.22e-1 | 1.25e-1 |
| dev nearest | ≈0 | 1.69e-2 | ≈0 | 5.05e-3 | ≈0 | 1.64e-2 | ≈0 | 8.39e-3 |
| ESI corrected, zeroGradient walls | 3.21e-3 | 3.32e-3 | 1.33e-3 | 1.35e-3 | 3.40e-3 | 3.51e-3 | 3.95e-2 | 4.26e-2 |
| ESI corrected, calculated walls | 3.14e-3 | 3.31e-3 | 1.33e-3 | 1.35e-3 | 2.02e-3 | 2.08e-3 | 3.95e-2 | 4.25e-2 |
| ESI limited, zeroGradient walls | 3.22e-3 | 3.34e-3 | 7.43e-4 | 7.56e-4 | 3.57e-3 | 3.68e-3 | 3.08e-2 | 3.34e-2 |
| ESI limited, calculated walls | 3.11e-3 | 3.28e-3 | 7.43e-4 | 7.56e-4 | 2.00e-3 | 2.08e-3 | 3.08e-2 | 3.35e-2 |

**250 round trips, Linf error on A**

| method | linear, hex60→hex113 | linear, hex113→hex60 | narrow hill, hex60→hex113 | narrow hill, hex113→hex60 | wide hill, hex60→hex113 | wide hill, hex113→hex60 | disc, hex60→hex113 | disc, hex113→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 3.76e-1 | 3.95e-1 | 2.59e-1 | 2.75e-1 | 2.84e-1 | 3.00e-1 | 7.12e-1 | 7.37e-1 |
| dev nearest | ≈0 | 4.42e-2 | ≈0 | 5.60e-2 | ≈0 | 5.56e-2 | ≈0 | 1.00 |
| ESI corrected, zeroGradient walls | 4.50e-2 | 5.95e-2 | 8.23e-3 | 8.81e-3 | 3.17e-2 | 4.17e-2 | 4.05e-1 | 4.77e-1 |
| ESI corrected, calculated walls | 1.31e-1 | 1.71e-1 | 8.23e-3 | 8.81e-3 | 2.81e-2 | 3.65e-2 | 4.05e-1 | 4.77e-1 |
| ESI limited, zeroGradient walls | 5.99e-2 | 7.93e-2 | 2.28e-2 | 2.62e-2 | 3.84e-2 | 5.13e-2 | 4.26e-1 | 5.15e-1 |
| ESI limited, calculated walls | 1.15e-1 | 1.39e-1 | 2.28e-2 | 2.62e-2 | 2.12e-2 | 2.95e-2 | 4.26e-1 | 5.15e-1 |

**Gain of 250-round-trip L1 error over first order**

| method | linear, hex60→hex113 | linear, hex113→hex60 | narrow hill, hex60→hex113 | narrow hill, hex113→hex60 | wide hill, hex60→hex113 | wide hill, hex113→hex60 | disc, hex60→hex113 | disc, hex113→hex60 |
|---|---|---|---|---|---|---|---|---|
| dev intersection | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| dev nearest | – | 4.6 | – | 7.69 | – | 6.02 | – | 14.9 |
| ESI corrected, zeroGradient walls | 24 | 23.3 | 29.1 | 28.7 | 28.8 | 28.1 | 3.09 | 2.94 |
| ESI corrected, calculated walls | 24.5 | 23.4 | 29.1 | 28.7 | 48.6 | 47.3 | 3.1 | 2.94 |
| ESI limited, zeroGradient walls | 23.9 | 23.2 | 52.1 | 51.3 | 27.5 | 26.8 | 3.97 | 3.74 |
| ESI limited, calculated walls | 24.7 | 23.7 | 52.1 | 51.3 | 49 | 47.4 | 3.97 | 3.74 |

**Costs: overshoot (% of range) and worst relative drift of the integral**

| method | overshoot, disc | overshoot, smooth profiles, worst | conservation drift, worst |
|---|---|---|---|
| dev intersection | 0 (hex60→hex113) / 0 (hex113→hex60) | 0 (wide hill, hex60→hex113) | 2.65e-15 (narrow hill, hex60→hex113) |
| dev nearest | 0 (hex60→hex113) / 0 (hex113→hex60) | 0 (wide hill, hex60→hex113) | 1.96e-3 (narrow hill, hex113→hex60) |
| ESI corrected, zeroGradient walls | 11.8 (hex60→hex113) / 11.6 (hex113→hex60) | 0.44 (narrow hill, hex60→hex113) | 1.97e-14 (narrow hill, hex113→hex60) |
| ESI corrected, calculated walls | 11.8 (hex60→hex113) / 11.6 (hex113→hex60) | 0.44 (narrow hill, hex60→hex113) | 1.95e-14 (narrow hill, hex60→hex113) |
| ESI limited, zeroGradient walls | 2.4 (hex60→hex113) / 1.6 (hex113→hex60) | 0.016 (narrow hill, hex113→hex60) | 1.95e-14 (narrow hill, hex60→hex113) |
| ESI limited, calculated walls | 2.4 (hex60→hex113) / 1.6 (hex113→hex60) | 0.016 (narrow hill, hex113→hex60) | 1.95e-14 (narrow hill, hex60→hex113) |

**Reading.** This pair has the polygonal pair's resolution with hexahedral
cells.
- The first-order errors after 250 round trips are close to the polygonal
  pair's: L1 0.039–0.125 here against 0.048–0.148 there.
- So are the corrected maps' errors. The median L1 gains are 25–36 here
  against 22–55 on the polygonal pair.
- `nearest` behaves as on the polygonal pair: an identity cycle on
  hex→hexC, and an error that stops growing after one cycle on hexC→hex
  (gain 4.6–15 in L1).
- The cell shape therefore did not cost the correction its advantage on this
  mesh. The exception is the linear profile, whose gain falls from 23–25
  (control) to 15–22 (polygonal) because Gauss linear is no longer exact
  there.


### 7.5 Overview over all classes

Median gain over first order after 250 round trips, L1 / Linf, over the class's
test sheets where both errors are above round-off.

| method | nested (L1 / Linf) | non-nested | polygonal | control |
|---|---|---|---|---|
| dev nearest | 0.803 / 0.503 | 8.57 / 6.72 | 8.66 / 5.71 | 6.86 / 5.16 |
| ESI corrected, zeroGradient walls | 35.5 / 2.78 | 27.1 / 8.66 | 22.6 / 6.68 | 26.1 / 7.77 |
| ESI corrected, calculated walls | 50.9 / 45.1 | 30.3 / 5.81 | 37.6 / 8.54 | 26.6 / 5.54 |
| ESI limited, zeroGradient walls | 33.1 / 1.76 | 26.8 / 7.18 | 22 / 4.84 | 25.4 / 6.06 |
| ESI limited, calculated walls | 53 / 9.55 | 35.2 / 6.06 | 54.8 / 8.71 | 36 / 6.73 |

Constant field (value 2), largest deviation over every cycle on either mesh:
- 0 for dev `intersection` and dev `nearest`, in all 16 runs;
- at most 1.9e-12 for every ESI map (reference).

Every method preserves constants to round-off.


### 7.6 Cost

Wall-clock seconds. dev: serial, one process, with up to four runs sharing the
machine; the mapper is built once per direction and applies its weights to every
field; one map is all five profiles. ESI: one `mapFieldsPar` call per map (read,
map, write), first-order and second-order maps, `zeroGradient` walls, from the
reference file. Not like for like (§5.5).

| class | order | dev: build A→B mapper (s) | dev: build B→A mapper (s) | dev: one map of 5 profiles (ms) | ESI cellVolumeWeight per call (s) | ESI corrected per call (s) | ESI limited per call (s) |
|---|---|---|---|---|---|---|---|
| nested | hex60→hex120 | 3.33 | 3.12 | 0.196 | 3.81 | 4.12 | 4.12 |
| nested | hex120→hex60 | 3.02 | 3.31 | 0.192 | 3.82 | 4.13 | 4.11 |
| non-nested | hex60→hex93 | 1.55 | 1.32 | 0.216 | 2.30 | 2.51 | 2.50 |
| non-nested | hex93→hex60 | 1.31 | 1.50 | 0.216 | 2.30 | 2.23 | 2.15 |
| polygonal | hex60→poly | 3.07 | 2.48 | 0.325 | 4.31 | 4.66 | 4.67 |
| polygonal | poly→hex60 | 2.45 | 3.01 | 0.420 | 4.30 | 4.65 | 4.04 |
| control | hex60→hex113 | 2.05 | 1.64 | 0.297 | 2.71 | 2.92 | 2.91 |
| control | hex113→hex60 | 1.62 | 2.01 | 0.286 | 2.69 | 1.94 | 1.88 |

**Reading.**
- **dev `intersection`.** All the time is in building the mapper, where the
  overlaps are computed: 1.3–3.3 s per direction on these meshes. Applying it
  costs 0.19–0.42 ms for the five profiles, so a mapper that is built once and
  used for many fields or many steps has a negligible per-field cost.
  By pair, building one direction took 3.0–3.3 s (nested), 1.3–1.6 s
  (non-nested), 2.5–3.1 s (polygonal) and 1.6–2.1 s (control); the polygonal
  pair is the slowest to apply (0.33–0.42 ms against 0.19–0.30 ms).
- **dev `nearest`** builds its mapper in 0.09–0.25 s, an order of magnitude
  faster, and maps in 0.12–0.18 ms.
- **ESI.** Each call costs 1.9–4.8 s and includes reading both meshes and the
  fields and writing the result. The corrected and limited maps cost between
  0.7 and 1.1 times the first-order call; the figures overlap with the scatter
  between runs: on the control pair's hexC→hex order the second-order series took
  0.7 times the first-order series' time per call, which cannot be a property
  of the method. So the gradient correction is a small addition to ESI's
  per-call cost, of the order of 10 % or less.
- What this does not show: the cost of a map inside a running solver, the
  parallel cost, and a like-for-like comparison of the mapping work alone
  (§8).

---

## 8. Limitations

- **Two dimensions, one resolution per pair.** The results are for one-layer
  slabs with `z`-independent profiles, at one resolution per pair. No
  convergence order was measured.
- **One polygonal mesh.** It is a regular square–octagon tiling, more than
  half quadrilateral (§4.1). Results on a less regular polyhedral mesh, or on
  3-D polyhedra, may differ.
- **Idealised walls.** The ESI `calculated` walls start from exact face
  averages. In a solver, wall values come from boundary conditions and are not
  necessarily exact.
- **One limiter.** Only `cellLimited` (minmod form) with coefficient 1 was
  tested for ESI. Other limiters (`cellMDLimited`, `faceLimited`,
  Venkatakrishnan) may trade accuracy against overshoot differently.
- **Reference error.** The reference cell averages carry a quadrature error,
  negligible except for the disc (up to about 1e-2 in a cell, §4.4).
- **No independent check on the polygonal pair.** On the Cartesian pairs
  ESI's corrected maps were checked against an independent emulation of
  formulas (2)–(4) written from ESI's source, and agree with it to round-off;
  on the polygonal pair they were not.
- **The ESI values are references, not part of the benchmark.** They were
  produced once, with ESI v2206 and a copy of `mapFieldsPar` that reads
  `fvSchemes` (§3.7), and are stored as printed to three significant digits.
  Running the tutorials needs no ESI installation, and the ESI rows are not
  regenerated.
- **The cost figures are not like for like.** dev's cost is the in-process
  mapper construction and application of the weights; ESI's is a whole program
  run per map (reading, mapping, writing), from runs of up to eight processes
  at a time on a shared machine. The ESI timings are indicative, and no
  difference between the three ESI methods smaller than their scatter should
  be read from them. dev's timings are one serial run per case on one machine
  and also vary from run to run.
- **The polygonal mesh is stored, not regenerated.** Running the mesher again
  gave the same cell count but a different numbering.
- **Uniform meshes only.** No graded meshes, and no meshes with hanging nodes
  as produced by refinement-based adaptive meshing.
- **Scalar fields only.** Vectors were not part of the test.
- **Serial runs.** The application runs in parallel too (`-parallel`), but the
  tutorials and the numbers here are serial.
- **Not tested here:** the mapping of a phase fraction together with a
  conserved quantity it carries, and any solver run after a remap.

---

## Appendix A — complete results per order and profile

[appendix-sheets.md](appendix-sheets.md) has one table per order and profile, with
every column of §5: dev rows measured by the tutorials, ESI rows from the
reference. It is the output of `python3 scripts/summary.py --sheets
tutorials/<case>...`, run after the tutorials.

## Appendix B — mesh metrics

Computed from the mesh files.

| mesh | cells | faces | Σ V | h (in-plane) | face planarity (max) | skewness (max) | non-orthogonality interior / boundary | faces per cell |
|---|---|---|---|---|---|---|---|---|
| 60² | 3 600 | 14 520 | 0.01 | 0.0166667 | 6.5e-15 | 1.3e-14 | 0° / 0° | 6 |
| 93² | 8 649 | 34 782 | 0.01 | 0.0107527 | 8.0e-15 | 2.1e-14 | 0° / 0° | 6 |
| 120² | 14 400 | 57 840 | 0.01 | 0.00833333 | 9.1e-15 | 3.3e-14 | 0° / 0° | 6 |
| 113² | 12 769 | 51 302 | 0.01 | 0.00884956 | 8.9e-15 | 2.5e-14 | 0° / 0° | 6 |
| polygonal | 12 625 | 62 818 | 0.01 | 0.00889988 | 1.1e-14 | 0.252 | 35.5° / 38.4° | 6 (6 696 cells), 10 (5 929 cells) |

Planarity is the largest distance of a face's points from its plane, divided by
the square root of the face area. Skewness is the largest distance between a
face centre and the point where the line joining the two cell centres crosses
the face, divided by the distance between the cell centres.

## Appendix C — reproduction

```bash
source <OpenFOAM-dev>/etc/bashrc
./Allwmake
cd tutorials && ./Allrun           # a few minutes; writes tutorials/results.md
cd .. && python3 scripts/summary.py --sheets tutorials/nestedPair \
    tutorials/nonNestedPair tutorials/polygonalPair tutorials/controlPair
```

The tables of §7 are the output of `scripts/summary.py` for the four cases. The
dev rows are measured; the ESI rows are read from `reference/esi-v2206.csv`
(error, drift and overshoot) and `reference/esi-v2206-timing.csv` (cost).

| | |
|---|---|
| dev | OpenFOAM-dev, commit `84333c37c7` |
| ESI | OpenFOAM-v2206 (api 2206, patch 0), library unmodified |
| decomposition | serial; each run is one process |
| the maps | `fvMeshToFvMesh`, `intersection` and `nearest`, srcToTgt of a `VolInternalField` |
