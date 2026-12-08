#include "project/graph.h"

#include <algorithm>
#include <limits>
#include <queue>
#include <stdexcept>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    return adjacency_.emplace(vertex, std::vector<Vertex>{}).second;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    addVertex(from);
    addVertex(to);
    if (containsEdge(from, to)) {
        return false;
    }

    adjacency_.at(from).push_back(to);
    weights_.emplace(std::make_pair(from, to), weight);
    return true;
}

bool Graph::removeVertex(const Vertex& vertex) {
    const auto vertexIt = adjacency_.find(vertex);
    if (vertexIt == adjacency_.end()) {
        return false;
    }

    for (const auto& neighbor : vertexIt->second) {
        weights_.erase(std::make_pair(vertex, neighbor));
    }
    for (auto& [from, neighbors] : adjacency_) {
        if (from == vertex) {
            continue;
        }
        neighbors.erase(std::remove(neighbors.begin(), neighbors.end(), vertex),
                        neighbors.end());
        weights_.erase(std::make_pair(from, vertex));
    }
    adjacency_.erase(vertexIt);
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    const auto fromIt = adjacency_.find(from);
    if (fromIt == adjacency_.end()) {
        return false;
    }

    auto& neighbors = fromIt->second;
    const auto edgeIt = std::find(neighbors.begin(), neighbors.end(), to);
    if (edgeIt == neighbors.end()) {
        return false;
    }

    neighbors.erase(edgeIt);
    weights_.erase(std::make_pair(from, to));
    return true;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    const auto fromIt = adjacency_.find(from);
    return fromIt != adjacency_.end() &&
           std::find(fromIt->second.begin(), fromIt->second.end(), to) !=
               fromIt->second.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    const auto it = adjacency_.find(vertex);
    if (it == adjacency_.end()) {
        throw std::out_of_range("Vertex does not exist");
    }
    return it->second;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    const auto it = weights_.find(std::make_pair(from, to));
    if (it == weights_.end()) {
        throw std::out_of_range("Edge does not exist");
    }
    return it->second;
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& to : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    std::vector<Vertex> result;
    const auto startIt = adjacency_.find(start);
    if (startIt == adjacency_.end()) {
        return result;
    }

    std::queue<Vertex> pending;
    std::unordered_set<Vertex> visited;
    pending.push(start);
    visited.insert(start);

    while (!pending.empty()) {
        Vertex current = pending.front();
        pending.pop();
        result.push_back(current);

        for (const auto& neighbor : adjacency_.at(current)) {
            if (visited.insert(neighbor).second) {
                pending.push(neighbor);
            }
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    std::vector<Vertex> result;
    const auto startIt = adjacency_.find(start);
    if (startIt == adjacency_.end()) {
        return result;
    }

    std::vector<Vertex> pending{start};
    std::unordered_set<Vertex> visited{start};
    while (!pending.empty()) {
        Vertex current = pending.back();
        pending.pop_back();
        result.push_back(current);

        const auto& adjacent = adjacency_.at(current);
        for (auto it = adjacent.rbegin(); it != adjacent.rend(); ++it) {
            if (visited.insert(*it).second) {
                pending.push_back(*it);
            }
        }
    }
    return result;
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }
    const auto reachable = bfs(from);
    return std::find(reachable.begin(), reachable.end(), to) != reachable.end();
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }

    const long long infinity = std::numeric_limits<long long>::max();
    std::unordered_map<Vertex, long long> distance;
    std::unordered_map<Vertex, Vertex> previous;
    for (const auto& [vertex, adjacent] : adjacency_) {
        distance.emplace(vertex, infinity);
    }
    distance.at(from) = 0;

    for (std::size_t pass = 1; pass < adjacency_.size(); ++pass) {
        bool updated = false;
        for (const auto& [source, adjacent] : adjacency_) {
            if (distance.at(source) == infinity) {
                continue;
            }
            for (const auto& destination : adjacent) {
                const long long candidate =
                    distance.at(source) + weights_.at(std::make_pair(source, destination));
                if (candidate < distance.at(destination)) {
                    distance.at(destination) = candidate;
                    previous.insert_or_assign(destination, source);
                    updated = true;
                }
            }
        }
        if (!updated) {
            break;
        }
    }

    std::queue<Vertex> affected;
    std::unordered_set<Vertex> affectedByNegativeCycle;
    for (const auto& [source, adjacent] : adjacency_) {
        if (distance.at(source) == infinity) {
            continue;
        }
        for (const auto& destination : adjacent) {
            const long long candidate =
                distance.at(source) + weights_.at(std::make_pair(source, destination));
            if (candidate < distance.at(destination) &&
                affectedByNegativeCycle.insert(destination).second) {
                affected.push(destination);
            }
        }
    }

    while (!affected.empty()) {
        const Vertex current = affected.front();
        affected.pop();
        for (const auto& neighbor : adjacency_.at(current)) {
            if (affectedByNegativeCycle.insert(neighbor).second) {
                affected.push(neighbor);
            }
        }
    }
    if (affectedByNegativeCycle.find(to) != affectedByNegativeCycle.end()) {
        throw std::domain_error("Shortest path is undefined due to a negative cycle");
    }

    if (distance.at(to) == infinity) {
        return {};
    }

    std::vector<Vertex> path;
    for (Vertex current = to;; current = previous.at(current)) {
        path.push_back(current);
        if (current == from) {
            break;
        }
    }
    std::reverse(path.begin(), path.end());
    return path;
}
