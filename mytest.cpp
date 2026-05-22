#include "graph.h"
#include <iostream>
using namespace std;

class Tester {
public:
    bool testAlternativeConstructor();
    bool testEmptyGraph();
    bool testBuildGraphInEmpty();
    bool testPathNotExist();
    bool testPathExists();
    bool theSecondPath();
    bool testPathSelfToSelf();
    bool testStartDoesNotExist();
    bool testEndDoesNotExist();
    bool testAssignmentOp();
};

int main() {
    Tester t;
    cout << "1. Alternative constructor (normal):     " << (t.testAlternativeConstructor() ? "PASS" : "FAIL") << endl;
    cout << "2. Empty graph (default constructor):    " << (t.testEmptyGraph() ? "PASS" : "FAIL") << endl;
    cout << "3. Build graph in empty object:          " << (t.testBuildGraphInEmpty() ? "PASS" : "FAIL") << endl;
    cout << "4. Path does not exist:                  " << (t.testPathNotExist() ? "PASS" : "FAIL") << endl;
    cout << "5. Path exists:                          " << (t.testPathExists() ? "PASS" : "FAIL") << endl;
    cout << "6. Second different path:                " << (t.theSecondPath() ? "PASS" : "FAIL") << endl;
    cout << "7. Path from node to itself:             " << (t.testPathSelfToSelf() ? "PASS" : "FAIL") << endl;
    cout << "8. Start node does not exist:            " << (t.testStartDoesNotExist() ? "PASS" : "FAIL") << endl;
    cout << "9. End node does not exist:              " << (t.testEndDoesNotExist() ? "PASS" : "FAIL") << endl;
    cout << "10. Assignment operator:                 " << (t.testAssignmentOp() ? "PASS" : "FAIL") << endl;
    return 0;
}

// === Tester method definitions go below ===

bool Tester::testAlternativeConstructor() {
    Graph g("data.txt");

    if (g.empty()) return false;
    if (g.m_numNodes != 6) return false;
    if (g.findNode(0) == nullptr) return false;
    if (g.findNode(5) == nullptr) return false;
    if (g.findNode(99) != nullptr) return false;

    // Verify NEWS pointers match the file
    if (g.findNode(0)->getEast()->getValue() != 1) return false;
    if (g.findNode(1)->getSouth()->getValue() != 2) return false;
    if (g.findNode(2)->getEast()->getValue() != 4) return false;
    if (g.findNode(2)->getWest()->getValue() != 3) return false;
    if (g.findNode(3)->getNorth()->getValue() != 0) return false;
    if (g.findNode(3)->getSouth()->getValue() != 5) return false;

    // Verify nullptr where -1 was in the file
    if (g.findNode(0)->getNorth() != nullptr) return false;
    if (g.findNode(4)->getEast() != nullptr) return false;
    if (g.findNode(5)->getWest() != nullptr) return false;

    return true;
}

bool Tester::testEmptyGraph() {
    Graph g;
    if (!g.empty()) return false;
    if (g.m_numNodes != 0) return false;
    if (g.m_head != nullptr) return false;
    return true;
}

bool Tester::testBuildGraphInEmpty() {
    Graph g;                                          // default constructor → empty
    g.buildGraph("data.txt");                         // load data into the empty graph

    if (g.empty()) return false;                      // should NOT be empty now
    if (g.m_numNodes != 6) return false;              // should have 6 nodes
    if (g.findNode(0) == nullptr) return false;       // node 0 should exist
    if (g.findNode(5) == nullptr) return false;       // node 5 should exist
    return true;
}

bool Tester::testPathExists() {
    Graph g("data.txt");
    if (!g.findPath(0, 5)) return false;
    if (g.m_path.empty()) return false;
    if (g.m_path.size() != 5) return false;        // exactly 5 nodes

    // Verify the full path is 0 -> 1 -> 2 -> 3 -> 5 (top to bottom of stack)
    int expected[] = {0, 1, 2, 3, 5};
    for (int i = 0; i < 5; i++) {
        if (g.m_path.top() != expected[i]) return false;
        g.m_path.pop();
    }

    return true;
}

bool Tester::testPathNotExist() {
    Graph g("data.txt");
    if (g.findPath(4, 0)) return false;
    if (!g.m_path.empty()) return false;
    return true;
}

bool Tester::theSecondPath() {
    Graph g("data.txt");

    // Find the original path (should succeed)
    if (!g.findPath(0, 5)) return false;

    // Now manually block the intermediate nodes (1, 2, 3) and try again.
    // We bypass the public wrapper (which would clear visited) by calling
    // the private recursive helper directly — allowed because Tester is a
    // friend of Graph.
    g.clearResult();
    g.clearVisited();
    g.findNode(1)->setVisited(true);
    g.findNode(2)->setVisited(true);
    g.findNode(3)->setVisited(true);

    Node* startNode = g.findNode(0);
    if (g.findPath(startNode, 5)) return false;   // if it finds anything, a 2nd path exists

    return true;
}

bool Tester::testPathSelfToSelf() {
    Graph g("data.txt");
    if (!g.findPath(3, 3)) return false;
    if (g.m_path.empty()) return false;
    if (g.m_path.top() != 3) return false;
    if (g.m_path.size() != 1) return false;
    return true;
}


bool Tester::testEndDoesNotExist() {
    Graph g("data.txt");
    if (g.findPath(99, 5)) return false;
    if (!g.m_path.empty()) return false;
    return true;
}

bool Tester::testStartDoesNotExist() {
    Graph g("data.txt");
    if (g.findPath(0, 99)) return false;
    if (!g.m_path.empty()) return false;
    return true;
}

bool Tester::testAssignmentOp() {
    // === Normal case ===
    Graph g1("data.txt");
    Graph g2;
    g2 = g1;

    if (g2.empty()) return false;
    if (g2.m_numNodes != 6) return false;
    if (g2.findNode(0) == nullptr) return false;
    if (g2.findNode(5) == nullptr) return false;

    // Pointer-level deep copy check (head)
    if (g2.m_head == g1.m_head) return false;

    // === Edge checks: correctness ===
    // From data.txt: 0 -> east -> 1
    if (g2.findNode(0)->getEast() == nullptr) return false;
    if (g2.findNode(0)->getEast()->getValue() != 1) return false;
    // From data.txt: 3 -> north -> 0
    if (g2.findNode(3)->getNorth() == nullptr) return false;
    if (g2.findNode(3)->getNorth()->getValue() != 0) return false;
    // From data.txt: 2 -> west -> 3
    if (g2.findNode(2)->getWest()->getValue() != 3) return false;

    // === Edge checks: deep copy at edge level ===
    // g2's "node 0's east pointer" should point to g2's node 1,
    // NOT to g1's node 1 (different objects in memory)
    if (g2.findNode(0)->getEast() == g1.findNode(0)->getEast()) return false;

    // === Destruction test ===
    g1.clearGraph();
    if (g2.empty()) return false;
    if (g2.m_numNodes != 6) return false;
    if (g2.findNode(0) == nullptr) return false;
    if (!g2.findPath(0, 5)) return false;       // path traversal still works → edges intact

    // === Empty case ===
    Graph g3;
    Graph g4;
    g4 = g3;

    if (!g4.empty()) return false;
    if (g4.m_numNodes != 0) return false;
    if (g4.m_head != nullptr) return false;

    return true;
}