#include <algorithm>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <catch2/catch_test_macros.hpp>

#include "DirectedGraph.hpp"

namespace {

struct RouteNode {
    int code = 0;
    std::string name;

    bool operator==(const RouteNode& other) const noexcept {
        return code == other.code && name == other.name;
    }

    bool operator<(const RouteNode& other) const noexcept {
        if (code != other.code) {
            return code < other.code;
        }
        return name < other.name;
    }
};

std::ostream& operator<<(std::ostream& out, const RouteNode& node) {
    out << node.name << "(" << node.code << ")";
    return out;
}

DirectedGraph<int> build_sample_graph() {
    DirectedGraph<int> graph;
    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);
    graph.add_vertex(4);
    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(2, 3);
    graph.add_edge(3, 1);
    graph.add_edge(4, 1);
    return graph;
}

} // namespace

TEST_CASE("DirectedGraph lifecycle: empty, clear, copy and move", "[graph][lifecycle]") {
    DirectedGraph<int> empty_graph;
    CHECK(empty_graph.empty());
    CHECK(empty_graph.vertex_count() == 0);
    CHECK(empty_graph.edge_count() == 0);
    CHECK_FALSE(empty_graph.has_vertex(1));
    CHECK_FALSE(empty_graph.has_edge(1, 2));

    DirectedGraph<int> original = build_sample_graph();
    CHECK_FALSE(original.empty());
    CHECK(original.vertex_count() == 4);
    CHECK(original.edge_count() == 5);

    DirectedGraph<int> copy_constructed(original);
    CHECK(copy_constructed == original);
    copy_constructed.remove_vertex(1);
    CHECK(copy_constructed != original);
    CHECK(original.vertex_count() == 4);

    DirectedGraph<int> copy_assigned;
    copy_assigned.add_vertex(99);
    copy_assigned = original;
    CHECK(copy_assigned == original);

    auto* self_copy = &copy_assigned;
    copy_assigned = *self_copy;
    CHECK(copy_assigned == original);

    DirectedGraph<int> move_constructed(std::move(copy_assigned));
    CHECK(move_constructed == original);
    CHECK(copy_assigned.empty());

    DirectedGraph<int> move_assigned;
    move_assigned.add_vertex(500);
    move_assigned = std::move(move_constructed);
    CHECK(move_assigned == original);
    CHECK(move_constructed.empty());

    auto* self_move = &move_assigned;
    move_assigned = std::move(*self_move);
    CHECK(move_assigned == original);

    move_assigned.clear();
    CHECK(move_assigned.empty());
    CHECK(move_assigned.vertex_count() == 0);
    CHECK(move_assigned.edge_count() == 0);
}

TEST_CASE("DirectedGraph presence, degrees, self-loops and removals", "[graph][operations]") {
    DirectedGraph<int> graph = build_sample_graph();

    CHECK(graph.has_vertex(1));
    CHECK(graph.has_vertex(4));
    CHECK_FALSE(graph.has_vertex(99));

    CHECK(graph.has_edge(1, 2));
    CHECK(graph.has_edge(3, 1));
    CHECK_FALSE(graph.has_edge(2, 1));
    CHECK_FALSE(graph.has_edge(1, 99));
    CHECK_FALSE(graph.has_edge(99, 1));

    CHECK(graph.out_degree(1) == 2);
    CHECK(graph.in_degree(1) == 2);
    CHECK(graph.vertex_degree(1) == 4);
    CHECK(graph.out_degree(4) == 1);
    CHECK(graph.in_degree(4) == 0);
    CHECK(graph.edge_degree(1, 2) == 4);
    CHECK(graph.edge_degree(1, 3) == 4);

    graph.add_edge(1, 1);
    CHECK(graph.has_edge(1, 1));
    CHECK(graph.edge_degree(1, 1) == 4);
    CHECK(graph.edge_degree(1, 2) == 5);

    graph.add_edge(2, 2);
    CHECK(graph.edge_degree(1, 2) == 6);

    graph.remove_edge(1, 1);
    graph.remove_edge(2, 2);
    graph.remove_edge(1, 2);
    CHECK_FALSE(graph.has_edge(1, 2));
    CHECK(graph.edge_count() == 4);

    graph.add_edge(3, 3);
    graph.remove_vertex(3);
    CHECK_FALSE(graph.has_vertex(3));
    CHECK_FALSE(graph.has_edge(1, 3));
    CHECK_FALSE(graph.has_edge(2, 3));
    CHECK_FALSE(graph.has_edge(3, 1));
    CHECK(graph.vertex_count() == 3);
    CHECK(graph.edge_count() == 1);
}

TEST_CASE("DirectedGraph exceptions on invalid operations", "[graph][exceptions]") {
    DirectedGraph<int> graph = build_sample_graph();
    DirectedGraph<int> other = build_sample_graph();

    CHECK_THROWS_AS(graph.add_vertex(1), std::invalid_argument);
    CHECK_THROWS_AS(graph.add_edge(1, 2), std::invalid_argument);
    CHECK_THROWS_AS(graph.add_edge(1, 99), std::out_of_range);
    CHECK_THROWS_AS(graph.add_edge(99, 1), std::out_of_range);

    CHECK_THROWS_AS(graph.remove_vertex(99), std::out_of_range);
    CHECK_THROWS_AS(graph.remove_edge(99, 1), std::out_of_range);
    CHECK_THROWS_AS(graph.remove_edge(1, 99), std::out_of_range);
    CHECK_THROWS_AS(graph.remove_edge(2, 1), std::out_of_range);

    CHECK_THROWS_AS(graph.out_degree(99), std::out_of_range);
    CHECK_THROWS_AS(graph.in_degree(99), std::out_of_range);
    CHECK_THROWS_AS(graph.vertex_degree(99), std::out_of_range);
    CHECK_THROWS_AS(graph.edge_degree(2, 1), std::out_of_range);
    CHECK_THROWS_AS(graph.edge_degree(99, 1), std::out_of_range);

    CHECK_THROWS_AS(graph.remove_vertex(graph.end()), std::out_of_range);
    CHECK_THROWS_AS(graph.remove_vertex(other.begin()), std::out_of_range);
    CHECK_THROWS_AS(graph.remove_edge(graph.edges_end()), std::out_of_range);
    CHECK_THROWS_AS(graph.remove_edge(other.edges_begin()), std::out_of_range);
    CHECK_THROWS_AS(graph.incident_edges_begin(99), std::out_of_range);
    CHECK_THROWS_AS(graph.adjacent_vertices_begin(99), std::out_of_range);
}

TEST_CASE("DirectedGraph vertex and edge iterators (forward, reverse, const, erase)", "[graph][iterators]") {
    DirectedGraph<int> graph = build_sample_graph();
    const DirectedGraph<int>& const_graph = graph;

    SECTION("Vertex iterators") {
        std::vector<int> forward(graph.begin(), graph.end());
        CHECK(forward == std::vector<int>{1, 2, 3, 4});

        std::vector<int> const_forward(const_graph.cbegin(), const_graph.cend());
        CHECK(const_forward == forward);

        std::vector<int> reverse(graph.rbegin(), graph.rend());
        CHECK(reverse == std::vector<int>{4, 3, 2, 1});

        std::vector<int> const_reverse(const_graph.crbegin(), const_graph.crend());
        CHECK(const_reverse == reverse);

        auto it = graph.begin();
        auto const_it = const_graph.begin();
        CHECK(it == const_it);
        CHECK(*it == 1);
        auto post_inc = it++;
        CHECK(*post_inc == 1);
        CHECK(*it == 2);
        auto post_dec = it--;
        CHECK(*post_dec == 2);
        CHECK(*it == 1);
        CHECK(it != graph.end());

        auto found = graph.find_vertex(3);
        REQUIRE(found != graph.end());
        CHECK(*found == 3);
        CHECK(const_graph.find_vertex(99) == const_graph.end());

        auto next_after = graph.remove_vertex(found);
        REQUIRE(next_after != graph.end());
        CHECK(*next_after == 4);
        CHECK_FALSE(graph.has_vertex(3));
    }

    SECTION("Edge iterators") {
        using Edge = std::pair<int, int>;
        std::vector<Edge> forward(graph.edges_begin(), graph.edges_end());
        std::vector<Edge> expected{Edge{1, 2}, Edge{1, 3}, Edge{2, 3}, Edge{3, 1}, Edge{4, 1}};
        CHECK(forward == expected);

        std::vector<Edge> const_forward(const_graph.edges_cbegin(), const_graph.edges_cend());
        CHECK(const_forward == expected);

        std::vector<Edge> reverse(graph.edges_rbegin(), graph.edges_rend());
        std::vector<Edge> expected_rev{Edge{4, 1}, Edge{3, 1}, Edge{2, 3}, Edge{1, 3}, Edge{1, 2}};
        CHECK(reverse == expected_rev);

        std::vector<Edge> const_reverse(const_graph.edges_crbegin(), const_graph.edges_crend());
        CHECK(const_reverse == expected_rev);

        auto rit = graph.edges_rbegin();
        CHECK(rit->first == 4);
        CHECK(rit->second == 1);

        auto edge_it = graph.find_edge(1, 3);
        REQUIRE(edge_it != graph.edges_end());
        CHECK(edge_it->first == 1);
        CHECK(edge_it->second == 3);
        CHECK(const_graph.find_edge(1, 3) != const_graph.edges_end());
        auto next_edge = graph.remove_edge(edge_it);
        REQUIRE(next_edge != graph.edges_end());
        CHECK(*next_edge == Edge{2, 3});
        CHECK_FALSE(graph.has_edge(1, 3));
        CHECK(graph.find_edge(1, 99) == graph.edges_end());
        CHECK(const_graph.find_edge(99, 1) == const_graph.edges_end());

        DirectedGraph<int> sparse;
        sparse.add_vertex(10);
        sparse.add_vertex(20);
        sparse.add_vertex(30);
        CHECK(sparse.edges_begin() == sparse.edges_end());
        sparse.add_edge(10, 20);
        sparse.add_edge(30, 10);
        sparse.add_vertex(40);
        std::vector<Edge> sparse_rev(sparse.edges_rbegin(), sparse.edges_rend());
        CHECK(sparse_rev == std::vector<Edge>{Edge{30, 10}, Edge{10, 20}});
        sparse.remove_edge(30, 10);
        auto sparse_end = sparse.edges_end();
        --sparse_end;
        CHECK(*sparse_end == Edge{10, 20});
    }

    SECTION("Iterator error checks") {
        DirectedGraph<int>::iterator default_v_it;
        CHECK_THROWS_AS(*default_v_it, std::out_of_range);
        CHECK_THROWS_AS(++default_v_it, std::out_of_range);
        CHECK_THROWS_AS(--default_v_it, std::out_of_range);

        auto v_begin = graph.begin();
        auto v_end = graph.end();
        CHECK_THROWS_AS(*v_end, std::out_of_range);
        CHECK_THROWS_AS(++v_end, std::out_of_range);
        CHECK_THROWS_AS(--v_begin, std::out_of_range);

        DirectedGraph<int> empty_graph;
        auto empty_v_end = empty_graph.end();
        auto empty_e_end = empty_graph.edges_end();
        CHECK_THROWS_AS(--empty_v_end, std::out_of_range);
        CHECK_THROWS_AS(--empty_e_end, std::out_of_range);

        auto e_begin = graph.edges_begin();
        auto e_end = graph.edges_end();
        CHECK_THROWS_AS(*e_end, std::out_of_range);
        CHECK_THROWS_AS(++e_end, std::out_of_range);
        CHECK_THROWS_AS(--e_begin, std::out_of_range);

        DirectedGraph<int>::edge_iterator default_e_it;
        CHECK_THROWS_AS(--default_e_it, std::out_of_range);
    }
}

TEST_CASE("DirectedGraph incident edge and adjacent vertex iterators", "[graph][neighborhood]") {
    DirectedGraph<int> graph = build_sample_graph();
    graph.add_edge(1, 1);
    const DirectedGraph<int>& const_graph = graph;
    using Edge = std::pair<int, int>;

    SECTION("Incident edge iterators") {
        std::vector<Edge> all_inc(graph.incident_edges_begin(1), graph.incident_edges_end(1));
        CHECK(all_inc == std::vector<Edge>{Edge{1, 2}, Edge{1, 3}, Edge{1, 1}, Edge{3, 1}, Edge{4, 1}});

        std::vector<Edge> all_rev(const_graph.incident_edges_crbegin(1),
                                  const_graph.incident_edges_crend(1));
        CHECK(all_rev == std::vector<Edge>{Edge{4, 1}, Edge{3, 1}, Edge{1, 1}, Edge{1, 3}, Edge{1, 2}});

        // Vertex with incoming edge only (no outgoing edges)
        graph.add_vertex(5);
        graph.add_edge(2, 5);
        std::vector<Edge> inc_five(graph.incident_edges_begin(5), graph.incident_edges_end(5));
        CHECK(inc_five == std::vector<Edge>{Edge{2, 5}});
        auto inc_five_begin = graph.incident_edges_begin(5);
        CHECK_THROWS_AS(--inc_five_begin, std::out_of_range);

        auto inc_it = graph.incident_edges_begin(1);
        CHECK(inc_it->first == 1);
        CHECK(inc_it != graph.incident_edges_begin(2));
        auto post_inc = inc_it++;
        CHECK(*post_inc == Edge{1, 2});
        auto post_dec = inc_it--;
        CHECK(*post_dec == Edge{1, 3});
        CHECK(*inc_it == Edge{1, 2});

        auto inc_end = graph.incident_edges_end(1);
        CHECK_THROWS_AS(*inc_end, std::out_of_range);
        CHECK_THROWS_AS(++inc_end, std::out_of_range);
        CHECK_THROWS_AS(--inc_it, std::out_of_range);

        DirectedGraph<int>::incident_edge_iterator default_inc;
        CHECK_THROWS_AS(--default_inc, std::out_of_range);
    }

    SECTION("Adjacent vertex iterators") {
        std::vector<int> all_adj(graph.adjacent_vertices_begin(1), graph.adjacent_vertices_end(1));
        CHECK(all_adj == std::vector<int>{2, 3, 1, 4});

        std::vector<int> adj_rev(const_graph.adjacent_vertices_crbegin(1),
                                 const_graph.adjacent_vertices_crend(1));
        CHECK(adj_rev == std::vector<int>{4, 1, 3, 2});

        graph.add_vertex(5);
        graph.add_edge(2, 5);
        std::vector<int> adj_five(graph.adjacent_vertices_begin(5), graph.adjacent_vertices_end(5));
        CHECK(adj_five == std::vector<int>{2});
        std::vector<int> adj_five_rev(graph.adjacent_vertices_rbegin(5),
                                      graph.adjacent_vertices_rend(5));
        CHECK(adj_five_rev == std::vector<int>{2});

        graph.add_vertex(6);
        CHECK(graph.adjacent_vertices_begin(6) == graph.adjacent_vertices_end(6));
        auto iso_end = graph.adjacent_vertices_end(6);
        CHECK_THROWS_AS(--iso_end, std::out_of_range);

        auto adj_it = graph.adjacent_vertices_begin(1);
        auto post_inc = adj_it++;
        CHECK(*post_inc == 2);
        CHECK(*adj_it == 3);
        auto post_dec = adj_it--;
        CHECK(*post_dec == 3);
        CHECK(*adj_it == 2);

        auto adj_end = graph.adjacent_vertices_end(1);
        CHECK_THROWS_AS(*adj_end, std::out_of_range);
    }
}

TEST_CASE("DirectedGraph comparison operators, text output and custom types", "[graph][compare]") {
    DirectedGraph<int> graph_a;
    graph_a.add_vertex(2);
    graph_a.add_vertex(1);
    graph_a.add_edge(1, 2);

    DirectedGraph<int> graph_b;
    graph_b.add_vertex(1);
    graph_b.add_vertex(2);
    graph_b.add_edge(1, 2);

    const DirectedGraph<int>& graph_b_ref = graph_b;
    CHECK(graph_b == graph_b_ref);
    CHECK(graph_a == graph_b);
    CHECK_FALSE(graph_a != graph_b);
    CHECK(graph_a <= graph_b);
    CHECK(graph_a >= graph_b);
    CHECK_FALSE(graph_a < graph_b);
    CHECK_FALSE(graph_a > graph_b);

    DirectedGraph<int> mismatch_a;
    mismatch_a.add_vertex(1);
    mismatch_a.add_vertex(2);
    mismatch_a.add_vertex(3);
    mismatch_a.add_edge(1, 2);

    DirectedGraph<int> mismatch_b;
    mismatch_b.add_vertex(1);
    mismatch_b.add_vertex(2);
    mismatch_b.add_vertex(3);
    mismatch_b.add_edge(1, 3);
    CHECK_FALSE(mismatch_a == mismatch_b);
    CHECK(mismatch_a != mismatch_b);

    DirectedGraph<int> graph_c;
    graph_c.add_vertex(1);
    graph_c.add_vertex(3);
    graph_c.add_edge(1, 3);
    CHECK(graph_a < graph_c);
    CHECK(graph_c > graph_a);

    DirectedGraph<int> graph_d = graph_b;
    graph_d.add_edge(2, 1);
    CHECK(graph_b < graph_d);
    CHECK(graph_d > graph_b);

    std::ostringstream out;
    out << graph_d;
    const std::string printed = out.str();
    CHECK(printed == graph_d.to_string());
    CHECK(printed.find("Vertices: [1, 2]") != std::string::npos);
    CHECK(printed.find("Edges: [1 -> 2, 2 -> 1]") != std::string::npos);

    DirectedGraph<RouteNode> route_graph;
    RouteNode minsk{1, "Minsk"};
    RouteNode berlin{2, "Berlin"};
    route_graph.add_vertex(minsk);
    route_graph.add_vertex(berlin);
    route_graph.add_edge(minsk, berlin);
    CHECK(route_graph.has_edge(minsk, berlin));
    CHECK(route_graph.out_degree(minsk) == 1);
    CHECK(route_graph.to_string().find("Minsk(1) -> Berlin(2)") != std::string::npos);
}
