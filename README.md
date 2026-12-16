# UAB-GEI — C++ Coursework and OpenStreetMap Route Finder

University coursework from the Computer Engineering degree at Universitat Autònoma de Barcelona. The larger project is a C++ route-finding implementation that parses an OpenStreetMap extract, builds a road graph, locates nearby road nodes and computes shortest paths.

## Route-finding project

The implementation is in [`Laboratori-Programacio/Proyecte/`](Laboratori-Programacio/Proyecte):

- **OSM parsing:** reads nodes and highway ways from an XML extract using the course's Xerces-C utilities.
- **Graph construction:** builds an undirected adjacency-matrix graph with Haversine distances in kilometres.
- **Spatial lookup:** indexes road coordinates in a BallTree and prunes regions using pivot/radius bounds.
- **Shortest path:** uses Dijkstra's algorithm over the graph and returns an empty path when endpoints are absent or disconnected.
- **Points of interest:** parses selected shops and restaurants and derives marker attributes from OSM tags.

The route query snaps points of interest to their nearest road nodes and then asks the graph for a path. Dijkstra is O(V²) because it scans the adjacency matrix and linearly selects the next vertex; the matrix also requires O(V²) memory.

## Other coursework

The repository also contains introductory C++ exercises and labs under [`Fonaments-Informatica/`](Fonaments-Informatica/) and [`Laboratori-Programacio/`](Laboratori-Programacio/). Course-provided base classes, rendering code and the DLL bridge are retained as supplied. The `*Solucio` classes and the route graph/spatial-search implementation contain the student work. Avoid using coursework solutions for graded assignments.

## Build and tests

The original project targets Visual Studio. XML parsing and the WPF bridge depend on MSVC and Xerces-C, and the WPF front end is not included in this repository. A complete application build is not configured for this repository.

The synthetic route tests for graph paths, disconnected components, Haversine distance, geographic centroids and nearest-node lookup can be built on a C++17 toolchain with:

```bash
g++ -std=c++17 -O0 -ffunction-sections -fdata-sections \
  -I Laboratori-Programacio/Proyecte \
  tests/route_tests.cpp \
  Laboratori-Programacio/Proyecte/GrafSolucio.cpp \
  Laboratori-Programacio/Proyecte/Util.cpp \
  Laboratori-Programacio/Proyecte/BallTree.cpp \
  -Wl,--gc-sections -o route-tests
./route-tests
```

These tests exercise the algorithmic subset on synthetic maps and do not require a live OSM service. The full parser, DLL and UI integration requires the course toolchain.

## Scope

This is an academic route-finding project, not production navigation software. The graph treats roads as undirected, does not model turn restrictions or road profiles, and uses an adjacency matrix that is unsuitable for large extracts. No OSM extract is bundled; use data under the applicable OpenStreetMap attribution and ODbL terms.

## Attribution

Course skeletons and the Xerces-C OSM parsing wrapper were provided by the course. Student implementation is distinguished by the `Solucio` classes and route graph/spatial-search code. Course-provided files marked `DO NOT TOUCH THIS` were left unchanged.

## License

No repository-wide license file is included. Respect the course terms and OpenStreetMap data licensing when reusing the project.
