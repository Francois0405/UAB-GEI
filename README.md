# UAB-GEI

Coursework from the Degree in Computer Engineering (GEI) at the Universitat Autònoma de Barcelona.
Mostly C++ exercises, plus one larger project: an OpenStreetMap route finder.

This repository is personal coursework. Course skeleton code (the base classes, the Xerces wrapper and the DLL bridge,
marked `DO NOT TOUCH THIS`) was provided by the course; the `*Solucio` classes, `GrafSolucio`, `BallTree` and the
parsing in `MapaSolucio` are the student's solutions. Please do not copy it for graded work.

## Contents

| Folder | What it holds |
|---|---|
| [`Fonaments-Informatica/`](Fonaments-Informatica) | Introductory programming exercises in C++ (units `1`, `3`, `4`, `5`, plus `Lab_Projects` and `Libraries`) |
| [`Laboratori-Programacio/Tema 0` … `Tema 7`](Laboratori-Programacio) | Lab exercises of the programming course, one folder per unit (`Tema 7` has no source files) |
| [`Laboratori-Programacio/Proyecte`](Laboratori-Programacio/Proyecte) | The OpenStreetMap route-finding project, described below |

Comments and identifiers are in Catalan.

## OpenStreetMap route finder (`Laboratori-Programacio/Proyecte`)

The program reads an OpenStreetMap XML extract, keeps the points of interest (shops and restaurants) and the roads,
builds a graph from the roads and finds the shortest path between two points of interest.

### How it works

| Step | Code | What it does |
|---|---|---|
| 1. XML parsing | `XML4OSMUtil` | Reads the file with Xerces-C and returns a flat list of `XmlElement` (element name, attributes, child tags). Only the direct children of the document root are read (`node`, `way`, …). |
| 2. Map building | `MapaSolucio::parsejaXmlElements` | A `node` with a `name` tag becomes a point of interest, unless it is tagged `highway`, `public_transport`, `access` or `entrance`. A `way` tagged `highway` becomes a road made of the coordinates of its `nd` references. |
| 3. Points of interest | `PuntDeInteresBotigaSolucio`, `PuntDeInteresRestaurantSolucio` | Shops carry `shop`, `opening_hours`, `wheelchair`; restaurants carry `cuisine`, `wheelchair`. `getColor()` picks the colour of the marker from those tags. |
| 4. Graph | `GrafSolucio` | Undirected graph stored as an adjacency matrix. Each road links consecutive nodes; the weight is the Haversine distance in kilometres. `-1` means no edge. Identical coordinates (tolerance 1e-9) are merged into one node. |
| 5. Nearest node | `BallTree` | Spatial index over the road nodes. Each ball stores a pivot and a radius; points are split between the two ends of the ball's diameter-like pair. `nodeMesProper` searches it with the usual "skip a ball that cannot contain a closer point" pruning. In-order, pre-order and post-order traversals are provided. |
| 6. Shortest path | `GrafSolucio::dijkstraModif`, `camiMesCurt` | Dijkstra over the matrix with a linear scan for the minimum, so O(V²). The path is rebuilt from the predecessor array. |
| 7. Query | `MapaSolucio::buscaCamiMesCurt` | Builds the graph and the ball tree, snaps both points of interest to their nearest road node, and returns the path. |

Geographic distances use the Haversine formula with an Earth radius of 6371 km (`Util::DistanciaHaversine`).

### Building

There is no build file in the repository (`*.sln` is git-ignored). The code was written as a Visual Studio C++ project
(precompiled headers `pch.h`, a DLL export file `DLL-Bridge.cpp`):

- `XML4OSMUtil` and `DLL-Bridge.cpp` are wrapped in `#if defined(_MSC_VER)` and need MSVC and the Xerces-C library.
- The rest of the logic (`GrafSolucio`, `BallTree`, `MapaSolucio`, `Util`) has no such guard. I have not compiled it with
  another toolchain, so portability is unverified.
- `mainT1.cpp` is a console test driver. It builds small test maps and prints the adjacency matrix.
- No OSM data file is included. Export an area from [openstreetmap.org](https://www.openstreetmap.org) as `.osm`.

The rendering front end that loaded the DLL (the course's WPF application) is not part of this repository.

### Status and known limitations

I read the code; I have not built it or run it for this documentation.

- **Shortest path to an unreachable node is not handled.** If the two nodes are in different components, `minDistance`
  returns `-1` and `dijkstraModif` then indexes with it (undefined behaviour). `camiMesCurt` has no "no route" result.
- **`Util::calcularPuntCentral` looks wrong.** The `z` component uses `sin(lon)` where the spherical centroid needs
  `sin(lat)`, and the final latitude/longitude formulas are not the standard ones. The ball pivots are therefore not true
  centroids. Since each radius is computed from its own pivot, the pruning stays correct, but the tree is not balanced
  as intended.
- **`BallTree::nodeMesProper`** discards the values returned by its recursive calls and relies on the output parameter
  `Q`; this works but is hard to read.
- **Performance.** `buscarCoordIdNode` scans every XML element for each `nd` reference, `inM_Nodes` is a linear search,
  and the matrix needs V² doubles. Large extracts will be slow and memory-hungry.
- **Modelling simplifications.** Roads are undirected (one-way streets ignored); coordinate `(0,0)` is treated as "not
  found"; every `highway` way is walkable.
- `shortestPath` in `DLL-Bridge.cpp` is an empty stub, so the route is not exposed to the UI from this repository.
- `GrafSolucio()` (the default constructor) prints a debugging message and leaves the matrix empty.
- No automated tests.

## License

No license file. This is academic work; all rights reserved unless stated otherwise.
