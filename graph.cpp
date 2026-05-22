// UMBC - CSEE - CMSC 341 - Spring 2026 - Proj5
// Do not write your name or campus ID in files
#include "graph.h"
Graph::Graph(){
    m_head = nullptr;
    m_numNodes = 0;
    stack<int> m_path;
}

Graph::Graph(string dataFile){
    m_head = nullptr;
    m_numNodes = 0;
    buildGraph(dataFile);
}

Graph::~Graph(){
    clearGraph();
}

void Graph::loadData(){
    int numNodes;
    int node, n, e, s, w; 
    ifstream dataFile;
    dataFile.open(m_dataFile);
    if (dataFile.is_open()) {
        dataFile >> numNodes;
        m_numNodes = numNodes;
        for (int i = 0; i < numNodes; i++) {
            dataFile >> node >> n >> e >> s >> w;
            insert(node, n, e, s, w);
        }
    }
    else
        //the following statement provides the reason if a file doesn't open
        //please note: not all platforms are providing the same message
        cerr << "Error: " << strerror(errno) << endl;
}

void Graph::insert(int node, int n, int e, int s, int w){
    Node* newNode = new Node(node);
    newNode->setNorth(findNode(n));
    newNode->setEast(findNode(e));
    newNode->setSouth(findNode(s));
    newNode->setWest(findNode(w));
    insertAtHead(newNode);
}

void Graph::insertAtHead(Node * aNode){
    aNode->setNext(m_head);
    m_head = aNode;
}

Node * Graph::findNode(int nodeValue){
    Node* temp = m_head;
    while (temp != nullptr) {
        if (temp->getValue() == nodeValue) {
            return temp;
        }
        temp = temp->m_next;
    }
    return nullptr;
}

bool Graph::findPath(int start, int end){
    clearResult();
    clearVisited();
    Node* startNode = findNode(start);
    if (startNode == nullptr){
        return false;
    } 
    return findPath(startNode, end);
}

bool Graph::findPath(Node* aNode, int end){
if (aNode == nullptr) return false;
    if (aNode->getVisited()) return false;
    aNode->setVisited(true);

    if (aNode->getValue() == end) {
        m_path.push(aNode->getValue());
        return true;
    }

    if (findPath(aNode->getNorth(), end) ||
        findPath(aNode->getEast(),  end) ||
        findPath(aNode->getSouth(), end) ||
        findPath(aNode->getWest(),  end)) {
        m_path.push(aNode->getValue());
        return true;
    }

    return false;
}

void Graph::dump(){
    while (!m_path.empty()) {
        cout << m_path.top();
        m_path.pop();
        if (!m_path.empty()) cout << " -> ";
    }
    cout << endl;
}

void Graph::clearResult(){
    while (!m_path.empty()) {
        m_path.pop();
    }
}

void Graph::clearVisited(){
    Node* temp = m_head;
    while (temp != nullptr) {
        temp->setVisited(false);
        temp = temp->m_next;
    }
    
}

void Graph::buildGraph(string file){
    clearGraph();
    m_dataFile = file;
    loadData();

    // Pass 2: fix up NEWS pointers
    ifstream dataFile(m_dataFile);
    if (dataFile.is_open()) {
        int dummy;
        dataFile >> dummy;        // skip count

        int v, n, e, s, w;
        for (int i = 0; i < m_numNodes; i++) {
            dataFile >> v >> n >> e >> s >> w;
            Node* current = findNode(v);
            current->setNorth(findNode(n));
            current->setEast(findNode(e));
            current->setSouth(findNode(s));
            current->setWest(findNode(w));
        }
    }
}

void Graph::clearGraph(){
    Node* temp = m_head;
    while (temp != nullptr) {
        Node* next = temp->m_next;
        delete temp;
        temp = next;
    }
    m_head = nullptr;
    m_numNodes = 0;
    clearResult();
}

const Graph& Graph::operator=(const Graph& rhs) {
    // Step 1: self-assignment guard
    if (this == &rhs) return *this;

    // Step 2: free our existing graph
    clearGraph();

    // Step 3: copy primitive/string members
    m_dataFile = rhs.m_dataFile;
    m_numNodes = rhs.m_numNodes;

    // Step 4a: First pass — clone every node (values only, no NEWS wiring yet)
    Node* temp = rhs.m_head;
    while (temp != nullptr) {
        Node* newNode = new Node(temp->getValue());
        insertAtHead(newNode);
        temp = temp->m_next;
    }

    // Step 4b: Second pass — wire NEWS pointers in the new graph
    temp = rhs.m_head;
    while (temp != nullptr) {
        Node* myNode = findNode(temp->getValue());
        if (temp->getNorth()) myNode->setNorth(findNode(temp->getNorth()->getValue()));
        if (temp->getEast())  myNode->setEast(findNode(temp->getEast()->getValue()));
        if (temp->getSouth()) myNode->setSouth(findNode(temp->getSouth()->getValue()));
        if (temp->getWest())  myNode->setWest(findNode(temp->getWest()->getValue()));
        temp = temp->m_next;
    }

    // Step 5: copy m_path (std::stack supports plain assignment, copies element-by-element)
    m_path = rhs.m_path;

    return *this;
}

bool Graph::empty() const		// is the list empty?
    { return m_head == nullptr; }