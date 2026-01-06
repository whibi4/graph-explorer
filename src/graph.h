#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <string>
#include <unordered_map>
#include <set>
#include <memory>
class Edge;
class Node;
class Property {
    public:
        virtual std::string getName() = 0;
        virtual ~Property() {}
};

class DataProprerty : public Property {
    public:
        std::string getName() override { return "DATA"; }
        DataProprerty(int data) : _data(data) {};
        int getData() { return _data; };
    private:
        int _data;
};

class GraphObject {
    public:
        virtual std::string getString() = 0;
        virtual void setProperty(const std::string& propertyName, Property* property) = 0;
        const Property* getProperty(const std::string& propName) const {
            const auto& it = _properties.find(propName);
            if (it != _properties.end()) {
                return it->second;
            }
            return nullptr;
        };
        unsigned getId() const { return _id; };
        GraphObject(unsigned id): _id(id) {}
        ~GraphObject() {
            for (auto& it : _properties) {
                delete it.second;
            }
        }
    protected:
        std::unordered_map<std::string, Property*>& getProperties() { return _properties; };
    private:
        unsigned _id;
        std::unordered_map<std::string, Property*> _properties;
};

class Edge : public GraphObject {
    public:
        inline static const std::set<std::string> _DEFAULT_EDGE_PROPRETIES;
        void setProperty(const std::string& propertyName, Property* property) override {
            const auto& it = _DEFAULT_EDGE_PROPRETIES.find(propertyName);
            if (it != _DEFAULT_EDGE_PROPRETIES.end()) {
                const auto& itt = getProperties().find(propertyName);
                if (itt != getProperties().end()) {
                    getProperties()[propertyName] = property;
                } else {
                    std::cout <<"[WRN]: Trying to overwrite property \""<<propertyName<<"\"\n";
                }
            } else {
                std::cerr <<"[ERR]: Undefined property \""<<propertyName<<"\"\n";
            }
        }
        std::string getString() override { return "Edge <" + std::to_string(getId()) + ">"; }
        const std::shared_ptr<Node>& getSource() const { return _source; }
        const std::shared_ptr<Node>& getTarget() const { return _target; }
        Edge(unsigned id, std::shared_ptr<Node> source, std::shared_ptr<Node> target): GraphObject(id), _source(source), _target(target) {}
        ~Edge() = default;
    private:
        std::shared_ptr<Node> _source;
        std::shared_ptr<Node> _target;
};

class Node : public GraphObject{
    public:
        inline static const std::set<std::string> _DEFAULT_NODE_PROPRETIES = {"DATA"};
        void setProperty(const std::string& propertyName, Property* property) override {
            const auto& it = _DEFAULT_NODE_PROPRETIES.find(propertyName);
            if (it != _DEFAULT_NODE_PROPRETIES.end()) {
                const auto& itt = getProperties().find(propertyName);
                if (itt == getProperties().end()) {
                    getProperties()[propertyName] = property;
                } else {
                    std::cout << "[WRN]: Trying to overwrite property \"" << propertyName << "\"\n";
                }
            } else {
                std::cerr <<"[ERR]: Undefined property \""<<propertyName<<"\"\n";
            }
        }
        std::string getString() override { return "Node <" + std::to_string(getId()) + "> DATA: " + std::to_string(static_cast<DataProprerty *>(const_cast<Property *>(getProperty("DATA")))->getData()); };
        Node(unsigned id):GraphObject(id) {};
        void addOutEdge(std::shared_ptr<Edge> edge) { _outEdes.push_back(edge); };
        void addInEdge(std::shared_ptr<Edge> edge) { _inEdes.push_back(edge); };
        std::vector<std::shared_ptr<Edge>> getOutEdges() { return _outEdes; };
        std::vector<std::shared_ptr<Edge>> getInEdges() { return _inEdes; };
        ~Node() = default;
    private:
        std::vector<std::shared_ptr<Edge>> _outEdes;
        std::vector<std::shared_ptr<Edge>> _inEdes;
};

class Graph {
    public:
        static Graph* createFromDataset(const std::string& dataset_name);
        void printGraphStats() const;


        std::string getString() const { return "Graph <N:" + std::to_string(_nodesCount) + ", E:" + std::to_string(_edgesCount) + ">"; };
        const size_t getNodesCount() const { return _nodesCount; }
        const size_t getEdgesCount() const { return _edgesCount; }
        const std::vector<std::shared_ptr<Node>>& getNodes() const { return _nodes; };
        const std::vector<std::shared_ptr<Edge>>& getEdges() const { return _edges; };
        const std::shared_ptr<Node>& getNode(unsigned id) const { return _nodes[id]; };
        ~Graph() = default;
    private:
        Graph(): _nodesCount(0), _edgesCount(0){};
        void CreateNode(Node* node);
        std::vector<std::shared_ptr<Node>> _nodes;
        std::vector<std::shared_ptr<Edge>> _edges;
        size_t             _nodesCount = 0;
        size_t             _edgesCount = 0;
};
