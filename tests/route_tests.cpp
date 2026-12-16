#include "../Laboratori-Programacio/Proyecte/BallTree.h"
#include "../Laboratori-Programacio/Proyecte/GrafSolucio.h"
#include "../Laboratori-Programacio/Proyecte/Util.h"

#include <cassert>
#include <cmath>
#include <limits>
#include <stack>
#include <vector>

static bool near(double a, double b, double epsilon = 1e-5) {
    return std::abs(a - b) <= epsilon;
}

static void test_connected_path() {
    const Coordinate a{0.0, 0.0}, b{0.0, 1.0}, c{0.0, 2.0};
    GrafSolucio graph({a, b, c}, {{0, 1, -1}, {1, 0, 1}, {-1, 1, 0}});
    std::stack<Coordinate> path;
    graph.camiMesCurt(a, c, path);
    assert(path.size() == 3);
    assert(near(path.top().lon, a.lon)); path.pop();
    assert(near(path.top().lon, b.lon)); path.pop();
    assert(near(path.top().lon, c.lon));
}

static void test_unreachable_and_isolated_vertices() {
    const Coordinate a{0.0, 0.0}, b{0.0, 1.0}, isolated{40.0, 3.0};
    GrafSolucio graph({a, b, isolated}, {{0, 2, -1}, {2, 0, -1}, {-1, -1, 0}});
    std::stack<Coordinate> path;
    graph.camiMesCurt(a, isolated, path);
    assert(path.empty());
    graph.camiMesCurt(isolated, b, path);
    assert(path.empty());
}

static void test_same_node_path() {
    const Coordinate a{41.0, 2.0};
    GrafSolucio graph({a}, {{0}});
    std::stack<Coordinate> path;
    graph.camiMesCurt(a, a, path);
    assert(path.size() == 1);
}

static void test_haversine_and_centroid() {
    assert(near(Util::DistanciaHaversine(0.0, 0.0, 0.0, 1.0), 111.1949, 0.01));
    std::vector<Coordinate> points{{0.0, 0.0}, {0.0, 2.0}};
    const Coordinate center = Util::calcularPuntCentral(points);
    assert(near(center.lat, 0.0));
    assert(near(center.lon, 1.0));

    std::vector<Coordinate> acrossDateLine{{0.0, 179.0}, {0.0, -179.0}};
    const Coordinate dateLineCenter = Util::calcularPuntCentral(acrossDateLine);
    assert(near(dateLineCenter.lat, 0.0));
    assert(near(std::abs(dateLineCenter.lon), 180.0));
}

static void test_ball_tree_matches_brute_force() {
    std::vector<Coordinate> points{
        {41.0, 2.0}, {41.02, 2.01}, {41.1, 2.2}, {42.0, 3.0},
        {40.5, 1.8}, {39.9, 2.5}, {41.4, 2.8}
    };
    BallTree tree;
    tree.construirArbre(points);
    for (const Coordinate query : std::vector<Coordinate>{{41.01, 2.0}, {0.0, 0.0}, {40.0, 2.4}}) {
        Coordinate result{0.0, 0.0};
        tree.nodeMesProper(query, result, &tree);
        double best = std::numeric_limits<double>::infinity();
        Coordinate expected{};
        for (const Coordinate point : points) {
            const double distance = Util::DistanciaHaversine(query, point);
            if (distance < best) { best = distance; expected = point; }
        }
        assert(near(result.lat, expected.lat));
        assert(near(result.lon, expected.lon));
    }
}

int main() {
    test_connected_path();
    test_unreachable_and_isolated_vertices();
    test_same_node_path();
    test_haversine_and_centroid();
    test_ball_tree_matches_brute_force();
}
