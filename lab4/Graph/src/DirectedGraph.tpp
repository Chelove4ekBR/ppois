#pragma once

#include <algorithm>
#include <memory>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <vector>

// ==================== Internal Nodes ====================

template <typename T>
DirectedGraph<T>::VertexNode::VertexNode(const T& val) : value(val) {}

template <typename T>
DirectedGraph<T>::EdgeNode::EdgeNode(VertexNode* source, VertexNode* target)
    : from(source), to(target), value(source->value, target->value) {}

// ==================== ListIterator ====================

template <typename T>
template <typename Node, typename Value>
DirectedGraph<T>::ListIterator<Node, Value>::ListIterator(
    const DirectedGraph* graph, const std::list<Node>* list,
    typename std::list<Node>::const_iterator it) noexcept
    : graph_(graph), list_(list), it_(it) {}

template <typename T>
template <typename Node, typename Value>
typename DirectedGraph<T>::template ListIterator<Node, Value>::reference
DirectedGraph<T>::ListIterator<Node, Value>::operator*() const {
    if (list_ == nullptr || it_ == list_->end()) {
        throw std::out_of_range("Невозможно разыменовать итератор.");
    }
    return it_->value;
}

template <typename T>
template <typename Node, typename Value>
typename DirectedGraph<T>::template ListIterator<Node, Value>::pointer
DirectedGraph<T>::ListIterator<Node, Value>::operator->() const {
    return std::addressof(**this);
}

template <typename T>
template <typename Node, typename Value>
typename DirectedGraph<T>::template ListIterator<Node, Value>&
DirectedGraph<T>::ListIterator<Node, Value>::operator++() {
    if (list_ == nullptr || it_ == list_->end()) {
        throw std::out_of_range("Невозможно сдвинуть итератор за конец.");
    }
    ++it_;
    return *this;
}

template <typename T>
template <typename Node, typename Value>
typename DirectedGraph<T>::template ListIterator<Node, Value>
DirectedGraph<T>::ListIterator<Node, Value>::operator++(int) {
    ListIterator prev_it = *this;
    ++(*this);
    return prev_it;
}

template <typename T>
template <typename Node, typename Value>
typename DirectedGraph<T>::template ListIterator<Node, Value>&
DirectedGraph<T>::ListIterator<Node, Value>::operator--() {
    if (list_ == nullptr || it_ == list_->begin()) {
        throw std::out_of_range("Невозможно уменьшить начальный или пустой итератор.");
    }
    --it_;
    return *this;
}

template <typename T>
template <typename Node, typename Value>
typename DirectedGraph<T>::template ListIterator<Node, Value>
DirectedGraph<T>::ListIterator<Node, Value>::operator--(int) {
    ListIterator prev_it = *this;
    --(*this);
    return prev_it;
}

template <typename T>
template <typename Node, typename Value>
bool DirectedGraph<T>::ListIterator<Node, Value>::operator==(
    const ListIterator& other) const noexcept {
    return list_ == other.list_ && (list_ == nullptr || it_ == other.it_);
}

template <typename T>
template <typename Node, typename Value>
bool DirectedGraph<T>::ListIterator<Node, Value>::operator!=(
    const ListIterator& other) const noexcept {
    return !(*this == other);
}

// ==================== IncidentIterator ====================

template <typename T>
template <typename Value, bool IsAdjacent>
DirectedGraph<T>::IncidentIterator<Value, IsAdjacent>::IncidentIterator(
    const DirectedGraph* graph, const VertexNode* anchor,
    bool in_incoming, typename std::list<EdgeNode*>::const_iterator it) noexcept
    : graph_(graph), anchor_(anchor), in_incoming_(in_incoming), it_(it) {}

template <typename T>
template <typename Value, bool IsAdjacent>
typename DirectedGraph<T>::template IncidentIterator<Value, IsAdjacent>::reference
DirectedGraph<T>::IncidentIterator<Value, IsAdjacent>::operator*() const {
    if (graph_ == nullptr || anchor_ == nullptr ||
        (in_incoming_ && it_ == anchor_->in_edges.end())) {
        throw std::out_of_range("Невозможно разыменовать итератор окрестности вершины.");
    }
    if constexpr (IsAdjacent) {
        return in_incoming_ ? (*it_)->from->value : (*it_)->to->value;
    } else {
        return (*it_)->value;
    }
}

template <typename T>
template <typename Value, bool IsAdjacent>
typename DirectedGraph<T>::template IncidentIterator<Value, IsAdjacent>::pointer
DirectedGraph<T>::IncidentIterator<Value, IsAdjacent>::operator->() const {
    return std::addressof(**this);
}

template <typename T>
template <typename Value, bool IsAdjacent>
typename DirectedGraph<T>::template IncidentIterator<Value, IsAdjacent>&
DirectedGraph<T>::IncidentIterator<Value, IsAdjacent>::operator++() {
    step_incident_forward(graph_, anchor_, in_incoming_, it_, IsAdjacent);
    return *this;
}

template <typename T>
template <typename Value, bool IsAdjacent>
typename DirectedGraph<T>::template IncidentIterator<Value, IsAdjacent>
DirectedGraph<T>::IncidentIterator<Value, IsAdjacent>::operator++(int) {
    IncidentIterator prev_it = *this;
    ++(*this);
    return prev_it;
}

template <typename T>
template <typename Value, bool IsAdjacent>
typename DirectedGraph<T>::template IncidentIterator<Value, IsAdjacent>&
DirectedGraph<T>::IncidentIterator<Value, IsAdjacent>::operator--() {
    step_incident_backward(graph_, anchor_, in_incoming_, it_, IsAdjacent);
    return *this;
}

template <typename T>
template <typename Value, bool IsAdjacent>
typename DirectedGraph<T>::template IncidentIterator<Value, IsAdjacent>
DirectedGraph<T>::IncidentIterator<Value, IsAdjacent>::operator--(int) {
    IncidentIterator prev_it = *this;
    --(*this);
    return prev_it;
}

template <typename T>
template <typename Value, bool IsAdjacent>
bool DirectedGraph<T>::IncidentIterator<Value, IsAdjacent>::operator==(
    const IncidentIterator& other) const noexcept {
    return graph_ == other.graph_ && anchor_ == other.anchor_ &&
           in_incoming_ == other.in_incoming_ &&
           (anchor_ == nullptr || it_ == other.it_);
}

template <typename T>
template <typename Value, bool IsAdjacent>
bool DirectedGraph<T>::IncidentIterator<Value, IsAdjacent>::operator!=(
    const IncidentIterator& other) const noexcept {
    return !(*this == other);
}

// ==================== DirectedGraph Core ====================

template <typename T>
DirectedGraph<T>::DirectedGraph(const DirectedGraph& other) {
    for (const VertexNode& vertex : other.vertices_) {
        add_vertex(vertex.value);
    }
    for (const EdgeNode& edge : other.edges_) {
        add_edge(edge.value.first, edge.value.second);
    }
}

template <typename T>
DirectedGraph<T>::~DirectedGraph() {
    clear();
}

template <typename T>
DirectedGraph<T>& DirectedGraph<T>::operator=(const DirectedGraph& other) {
    if (this == &other) {
        return *this;
    }
    DirectedGraph copied(other);
    std::swap(vertices_, copied.vertices_);
    std::swap(edges_, copied.edges_);
    return *this;
}

template <typename T>
DirectedGraph<T>& DirectedGraph<T>::operator=(DirectedGraph&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    vertices_ = std::move(other.vertices_);
    edges_ = std::move(other.edges_);
    return *this;
}

template <typename T>
bool DirectedGraph<T>::empty() const noexcept {
    return vertices_.empty();
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::vertex_count() const noexcept {
    return vertices_.size();
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::edge_count() const noexcept {
    return edges_.size();
}

template <typename T>
void DirectedGraph<T>::clear() noexcept {
    edges_.clear();
    vertices_.clear();
}

// ==================== Private Helpers ====================

template <typename T>
typename DirectedGraph<T>::VertexNode* DirectedGraph<T>::find_vertex_node(const T& value) const {
    for (const VertexNode& vertex : vertices_) {
        if (vertex.value == value) {
            return const_cast<VertexNode*>(&vertex);
        }
    }
    return nullptr;
}

template <typename T>
typename DirectedGraph<T>::VertexNode* DirectedGraph<T>::require_vertex(const T& value) const {
    VertexNode* vertex = find_vertex_node(value);
    if (vertex == nullptr) {
        throw std::out_of_range("Вершина не найдена в графе.");
    }
    return vertex;
}

template <typename T>
typename DirectedGraph<T>::EdgeNode*
DirectedGraph<T>::find_edge_node(const VertexNode* from, const VertexNode* to) const {
    for (EdgeNode* edge : from->out_edges) {
        if (edge->to == to) {
            return edge;
        }
    }
    return nullptr;
}

template <typename T>
void DirectedGraph<T>::erase_edge_node(EdgeNode* edge) noexcept {
    edge->from->out_edges.remove(edge);
    edge->to->in_edges.remove(edge);
    edges_.erase(edge->list_pos);
}

template <typename T>
bool DirectedGraph<T>::should_skip_incoming(const DirectedGraph* graph, const VertexNode* anchor,
                                            const EdgeNode* edge, bool deduplicate_mutual) noexcept {
    if (edge->from == anchor) {
        return true;
    }
    return deduplicate_mutual && graph->find_edge_node(anchor, edge->from) != nullptr;
}

template <typename T>
void DirectedGraph<T>::skip_incoming_forward(const DirectedGraph* graph, const VertexNode* anchor,
                                             typename std::list<EdgeNode*>::const_iterator& it,
                                             bool deduplicate_mutual) noexcept {
    while (it != anchor->in_edges.end() &&
           should_skip_incoming(graph, anchor, *it, deduplicate_mutual)) {
        ++it;
    }
}

template <typename T>
void DirectedGraph<T>::step_incident_forward(const DirectedGraph* graph, const VertexNode* anchor,
                                             bool& in_incoming,
                                             typename std::list<EdgeNode*>::const_iterator& it,
                                             bool deduplicate_mutual) {
    if (graph == nullptr || anchor == nullptr) {
        throw std::out_of_range("Итератор не инициализирован.");
    }
    if (!in_incoming) {
        ++it;
        if (it == anchor->out_edges.end()) {
            in_incoming = true;
            it = anchor->in_edges.begin();
            skip_incoming_forward(graph, anchor, it, deduplicate_mutual);
        }
        return;
    }
    if (it == anchor->in_edges.end()) {
        throw std::out_of_range("Невозможно сдвинуть итератор за конец.");
    }
    ++it;
    skip_incoming_forward(graph, anchor, it, deduplicate_mutual);
}

template <typename T>
void DirectedGraph<T>::step_incident_backward(const DirectedGraph* graph, const VertexNode* anchor,
                                              bool& in_incoming,
                                              typename std::list<EdgeNode*>::const_iterator& it,
                                              bool deduplicate_mutual) {
    if (graph == nullptr || anchor == nullptr) {
        throw std::out_of_range("Итератор не инициализирован.");
    }
    if (in_incoming) {
        while (it != anchor->in_edges.begin()) {
            --it;
            if (!should_skip_incoming(graph, anchor, *it, deduplicate_mutual)) {
                return;
            }
        }
        if (anchor->out_edges.empty()) {
            throw std::out_of_range("Невозможно уменьшить начальный итератор.");
        }
        in_incoming = false;
        it = anchor->out_edges.end();
    }
    if (it == anchor->out_edges.begin()) {
        throw std::out_of_range("Невозможно уменьшить начальный итератор.");
    }
    --it;
}

// ==================== Queries, Modifiers & Comparisons ====================

template <typename T>
bool DirectedGraph<T>::has_vertex(const T& value) const {
    return find_vertex_node(value) != nullptr;
}

template <typename T>
bool DirectedGraph<T>::has_edge(const T& from, const T& to) const {
    const VertexNode* source = find_vertex_node(from);
    const VertexNode* target = find_vertex_node(to);
    return source != nullptr && target != nullptr && find_edge_node(source, target) != nullptr;
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::out_degree(const T& vertex) const {
    return require_vertex(vertex)->out_edges.size();
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::in_degree(const T& vertex) const {
    return require_vertex(vertex)->in_edges.size();
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::vertex_degree(const T& vertex) const {
    const VertexNode* node = require_vertex(vertex);
    return node->out_edges.size() + node->in_edges.size();
}

template <typename T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::edge_degree(const T& from,
                                                                   const T& to) const {
    const VertexNode* source = require_vertex(from);
    const VertexNode* target = require_vertex(to);
    if (find_edge_node(source, target) == nullptr) {
        throw std::out_of_range("Ребро не найдено в графе.");
    }

    constexpr size_type kEndpointsPerEdge = 2;
    const size_type source_deg = source->out_edges.size() + source->in_edges.size();
    if (source == target) {
        return source_deg - kEndpointsPerEdge;
    }

    const size_type target_deg = target->out_edges.size() + target->in_edges.size();
    size_type duplicate_count = 0;
    if (find_edge_node(target, source) != nullptr) {
        ++duplicate_count;
    }
    if (find_edge_node(source, source) != nullptr) {
        ++duplicate_count;
    }
    if (find_edge_node(target, target) != nullptr) {
        ++duplicate_count;
    }
    return source_deg + target_deg - kEndpointsPerEdge - duplicate_count;
}

template <typename T>
typename DirectedGraph<T>::iterator DirectedGraph<T>::find_vertex(const T& value) const {
    for (auto it = vertices_.begin(); it != vertices_.end(); ++it) {
        if (it->value == value) {
            return iterator(this, &vertices_, it);
        }
    }
    return end();
}

template <typename T>
typename DirectedGraph<T>::edge_iterator DirectedGraph<T>::find_edge(const T& from,
                                                                     const T& to) const {
    const VertexNode* source = find_vertex_node(from);
    const VertexNode* target = find_vertex_node(to);
    if (source == nullptr || target == nullptr) {
        return edges_end();
    }
    const EdgeNode* edge = find_edge_node(source, target);
    return edge == nullptr ? edges_end() : edge_iterator(this, &edges_, edge->list_pos);
}

template <typename T>
typename DirectedGraph<T>::iterator DirectedGraph<T>::add_vertex(const T& value) {
    if (has_vertex(value)) {
        throw std::invalid_argument("Вершина уже существует в графе.");
    }
    vertices_.emplace_back(value);
    return iterator(this, &vertices_, std::prev(vertices_.end()));
}

template <typename T>
typename DirectedGraph<T>::edge_iterator DirectedGraph<T>::add_edge(const T& from, const T& to) {
    VertexNode* source = require_vertex(from);
    VertexNode* target = require_vertex(to);
    if (find_edge_node(source, target) != nullptr) {
        throw std::invalid_argument("Ребро уже существует в графе.");
    }
    edges_.emplace_back(source, target);
    auto edge_it = std::prev(edges_.end());
    edge_it->list_pos = edge_it;
    source->out_edges.push_back(&(*edge_it));
    target->in_edges.push_back(&(*edge_it));
    return edge_iterator(this, &edges_, edge_it);
}

template <typename T>
void DirectedGraph<T>::remove_vertex(const T& value) {
    remove_vertex(find_vertex(value));
}

template <typename T>
void DirectedGraph<T>::remove_edge(const T& from, const T& to) {
    VertexNode* source = require_vertex(from);
    VertexNode* target = require_vertex(to);
    EdgeNode* edge = find_edge_node(source, target);
    if (edge == nullptr) {
        throw std::out_of_range("Ребро не найдено в графе.");
    }
    erase_edge_node(edge);
}

template <typename T>
typename DirectedGraph<T>::iterator DirectedGraph<T>::remove_vertex(iterator position) {
    if (position.graph_ != this || position.it_ == vertices_.end()) {
        throw std::out_of_range("Некорректный итератор вершины для удаления.");
    }
    auto* target = const_cast<VertexNode*>(&(*position.it_));
    while (!target->out_edges.empty()) {
        erase_edge_node(target->out_edges.front());
    }
    while (!target->in_edges.empty()) {
        erase_edge_node(target->in_edges.front());
    }
    return iterator(this, &vertices_, vertices_.erase(position.it_));
}

template <typename T>
typename DirectedGraph<T>::edge_iterator DirectedGraph<T>::remove_edge(edge_iterator position) {
    if (position.graph_ != this || position.it_ == edges_.end()) {
        throw std::out_of_range("Некорректный итератор ребра для удаления.");
    }
    auto* edge = const_cast<EdgeNode*>(&(*position.it_));
    edge->from->out_edges.remove(edge);
    edge->to->in_edges.remove(edge);
    return edge_iterator(this, &edges_, edges_.erase(position.it_));
}

template <typename T>
bool DirectedGraph<T>::operator==(const DirectedGraph& other) const {
    if (this == &other) {
        return true;
    }
    if (vertices_.size() != other.vertices_.size() || edges_.size() != other.edges_.size()) {
        return false;
    }
    for (const VertexNode& vertex : vertices_) {
        const VertexNode* other_vertex = other.find_vertex_node(vertex.value);
        if (other_vertex == nullptr || vertex.out_edges.size() != other_vertex->out_edges.size()) {
            return false;
        }
        for (const EdgeNode* edge : vertex.out_edges) {
            if (!other.has_edge(edge->from->value, edge->to->value)) {
                return false;
            }
        }
    }
    return true;
}

template <typename T>
bool DirectedGraph<T>::operator!=(const DirectedGraph& other) const {
    return !(*this == other);
}

template <typename T>
bool DirectedGraph<T>::operator<(const DirectedGraph& other) const {
    std::vector<T> left_vertices(cbegin(), cend());
    std::vector<T> right_vertices(other.cbegin(), other.cend());
    std::sort(left_vertices.begin(), left_vertices.end());
    std::sort(right_vertices.begin(), right_vertices.end());
    if (left_vertices != right_vertices) {
        return left_vertices < right_vertices;
    }

    std::vector<edge_type> left_edges(edges_cbegin(), edges_cend());
    std::vector<edge_type> right_edges(other.edges_cbegin(), other.edges_cend());
    std::sort(left_edges.begin(), left_edges.end());
    std::sort(right_edges.begin(), right_edges.end());
    return left_edges < right_edges;
}

template <typename T>
bool DirectedGraph<T>::operator>(const DirectedGraph& other) const {
    return other < *this;
}

template <typename T>
bool DirectedGraph<T>::operator<=(const DirectedGraph& other) const {
    return !(other < *this);
}

template <typename T>
bool DirectedGraph<T>::operator>=(const DirectedGraph& other) const {
    return !(*this < other);
}

// ==================== Iterator Accessors ====================

template <typename T>
typename DirectedGraph<T>::iterator DirectedGraph<T>::begin() const noexcept {
    return iterator(this, &vertices_, vertices_.begin());
}

template <typename T>
typename DirectedGraph<T>::iterator DirectedGraph<T>::end() const noexcept {
    return iterator(this, &vertices_, vertices_.end());
}

template <typename T>
typename DirectedGraph<T>::const_iterator DirectedGraph<T>::cbegin() const noexcept {
    return begin();
}

template <typename T>
typename DirectedGraph<T>::const_iterator DirectedGraph<T>::cend() const noexcept {
    return end();
}

template <typename T>
typename DirectedGraph<T>::reverse_iterator DirectedGraph<T>::rbegin() const noexcept {
    return reverse_iterator(end());
}

template <typename T>
typename DirectedGraph<T>::reverse_iterator DirectedGraph<T>::rend() const noexcept {
    return reverse_iterator(begin());
}

template <typename T>
typename DirectedGraph<T>::const_reverse_iterator DirectedGraph<T>::crbegin() const noexcept {
    return rbegin();
}

template <typename T>
typename DirectedGraph<T>::const_reverse_iterator DirectedGraph<T>::crend() const noexcept {
    return rend();
}

template <typename T>
typename DirectedGraph<T>::edge_iterator DirectedGraph<T>::edges_begin() const noexcept {
    return edge_iterator(this, &edges_, edges_.begin());
}

template <typename T>
typename DirectedGraph<T>::edge_iterator DirectedGraph<T>::edges_end() const noexcept {
    return edge_iterator(this, &edges_, edges_.end());
}

template <typename T>
typename DirectedGraph<T>::const_edge_iterator DirectedGraph<T>::edges_cbegin() const noexcept {
    return edges_begin();
}

template <typename T>
typename DirectedGraph<T>::const_edge_iterator DirectedGraph<T>::edges_cend() const noexcept {
    return edges_end();
}

template <typename T>
typename DirectedGraph<T>::reverse_edge_iterator DirectedGraph<T>::edges_rbegin() const noexcept {
    return reverse_edge_iterator(edges_end());
}

template <typename T>
typename DirectedGraph<T>::reverse_edge_iterator DirectedGraph<T>::edges_rend() const noexcept {
    return reverse_edge_iterator(edges_begin());
}

template <typename T>
typename DirectedGraph<T>::const_reverse_edge_iterator
DirectedGraph<T>::edges_crbegin() const noexcept {
    return edges_rbegin();
}

template <typename T>
typename DirectedGraph<T>::const_reverse_edge_iterator
DirectedGraph<T>::edges_crend() const noexcept {
    return edges_rend();
}

template <typename T>
typename DirectedGraph<T>::incident_edge_iterator
DirectedGraph<T>::incident_edges_begin(const T& vertex) const {
    const VertexNode* anchor = require_vertex(vertex);
    if (!anchor->out_edges.empty()) {
        return incident_edge_iterator(this, anchor, false, anchor->out_edges.begin());
    }
    return incident_edge_iterator(this, anchor, true, anchor->in_edges.begin());
}

template <typename T>
typename DirectedGraph<T>::incident_edge_iterator
DirectedGraph<T>::incident_edges_end(const T& vertex) const {
    const VertexNode* anchor = require_vertex(vertex);
    return incident_edge_iterator(this, anchor, true, anchor->in_edges.end());
}

template <typename T>
typename DirectedGraph<T>::const_incident_edge_iterator
DirectedGraph<T>::incident_edges_cbegin(const T& vertex) const {
    return incident_edges_begin(vertex);
}

template <typename T>
typename DirectedGraph<T>::const_incident_edge_iterator
DirectedGraph<T>::incident_edges_cend(const T& vertex) const {
    return incident_edges_end(vertex);
}

template <typename T>
typename DirectedGraph<T>::reverse_incident_edge_iterator
DirectedGraph<T>::incident_edges_rbegin(const T& vertex) const {
    return reverse_incident_edge_iterator(incident_edges_end(vertex));
}

template <typename T>
typename DirectedGraph<T>::reverse_incident_edge_iterator
DirectedGraph<T>::incident_edges_rend(const T& vertex) const {
    return reverse_incident_edge_iterator(incident_edges_begin(vertex));
}

template <typename T>
typename DirectedGraph<T>::const_reverse_incident_edge_iterator
DirectedGraph<T>::incident_edges_crbegin(const T& vertex) const {
    return incident_edges_rbegin(vertex);
}

template <typename T>
typename DirectedGraph<T>::const_reverse_incident_edge_iterator
DirectedGraph<T>::incident_edges_crend(const T& vertex) const {
    return incident_edges_rend(vertex);
}

template <typename T>
typename DirectedGraph<T>::adjacent_vertex_iterator
DirectedGraph<T>::adjacent_vertices_begin(const T& vertex) const {
    const VertexNode* anchor = require_vertex(vertex);
    if (!anchor->out_edges.empty()) {
        return adjacent_vertex_iterator(this, anchor, false, anchor->out_edges.begin());
    }
    auto it = anchor->in_edges.begin();
    skip_incoming_forward(this, anchor, it, true);
    return adjacent_vertex_iterator(this, anchor, true, it);
}

template <typename T>
typename DirectedGraph<T>::adjacent_vertex_iterator
DirectedGraph<T>::adjacent_vertices_end(const T& vertex) const {
    const VertexNode* anchor = require_vertex(vertex);
    return adjacent_vertex_iterator(this, anchor, true, anchor->in_edges.end());
}

template <typename T>
typename DirectedGraph<T>::const_adjacent_vertex_iterator
DirectedGraph<T>::adjacent_vertices_cbegin(const T& vertex) const {
    return adjacent_vertices_begin(vertex);
}

template <typename T>
typename DirectedGraph<T>::const_adjacent_vertex_iterator
DirectedGraph<T>::adjacent_vertices_cend(const T& vertex) const {
    return adjacent_vertices_end(vertex);
}

template <typename T>
typename DirectedGraph<T>::reverse_adjacent_vertex_iterator
DirectedGraph<T>::adjacent_vertices_rbegin(const T& vertex) const {
    return reverse_adjacent_vertex_iterator(adjacent_vertices_end(vertex));
}

template <typename T>
typename DirectedGraph<T>::reverse_adjacent_vertex_iterator
DirectedGraph<T>::adjacent_vertices_rend(const T& vertex) const {
    return reverse_adjacent_vertex_iterator(adjacent_vertices_begin(vertex));
}

template <typename T>
typename DirectedGraph<T>::const_reverse_adjacent_vertex_iterator
DirectedGraph<T>::adjacent_vertices_crbegin(const T& vertex) const {
    return adjacent_vertices_rbegin(vertex);
}

template <typename T>
typename DirectedGraph<T>::const_reverse_adjacent_vertex_iterator
DirectedGraph<T>::adjacent_vertices_crend(const T& vertex) const {
    return adjacent_vertices_rend(vertex);
}

// ==================== Text Output ====================

template <typename T>
std::string DirectedGraph<T>::to_string() const {
    std::ostringstream stream;
    stream << *this;
    return stream.str();
}

template <typename T>
std::ostream& operator<<(std::ostream& out, const DirectedGraph<T>& graph) {
    out << "DirectedGraph(vertices=" << graph.vertex_count()
        << ", edges=" << graph.edge_count() << ") {\n  Vertices: [";
    bool first_vertex = true;
    std::for_each(graph.cbegin(), graph.cend(), [&](const T& vertex) {
        if (!first_vertex) {
            out << ", ";
        }
        out << vertex;
        first_vertex = false;
    });
    out << "]\n  Edges: [";
    bool first_edge = true;
    std::for_each(graph.edges_cbegin(), graph.edges_cend(), [&](const std::pair<T, T>& edge) {
        if (!first_edge) {
            out << ", ";
        }
        out << edge.first << " -> " << edge.second;
        first_edge = false;
    });
    out << "]\n}";
    return out;
}
