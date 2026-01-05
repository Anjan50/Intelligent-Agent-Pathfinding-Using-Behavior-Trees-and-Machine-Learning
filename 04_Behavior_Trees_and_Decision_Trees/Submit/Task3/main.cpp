#include <bits/stdc++.h>
#include "includes/KinematicData.h"
#include <SFML/Graphics.hpp>
#include "includes/SteeringOutput.h"
#include "includes/SteeringBehavior.h"
// #include "PositionMatching.cpp"
#include "Wander.cpp"
// #include "OrientationMatching.cpp"#include <deque>
#include <utility>
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/dijkstra_shortest_paths.hpp>
#include <boost/property_map/property_map.hpp>
#include <boost/graph/graph_traits.hpp>
#include <cmath>
#include <boost/archive/text_oarchive.hpp>
#include <boost/archive/text_iarchive.hpp>
#include <boost/archive/text_oarchive.hpp>
#include <boost/archive/text_iarchive.hpp>
#include <boost/graph/graphviz.hpp>

using namespace std;
using namespace boost;

const double infinity = std::numeric_limits<double>::infinity();
#define INF INT_MAX

const sf::Vector2f defaultPosition(100.f, 355.f);
const sf::Vector2f spawnPosition1(80.f, 100.f);
const sf::Vector2f spawnPosition2(325.f, 125.f);
const sf::Vector2f spawnPosition3(50.f, 365.f);
const sf::Vector2f spawnPosition4(425.f, 365.f);
int spawnIndex = 1;

// Intialize Behavior Matching class
PositionMatching positionMatching;
OrientationMatching orientationMatching;
Wander wander;
sf::Vector2f wanderPoint = spawnPosition1;
float wanderOffset = 75.f;
int wanderRadius = 20; // max change in orientation
int wanderDistance = rand() % 50;


sf::Clock deltaClockSM;
sf::Clock deltaClock;
sf::Clock deltaClockWander;

sf::Texture texture;
sf::Texture textureTarget;

int limit = 3;
int eatenSoFar = 0;

sf::Vector2f getSpawnPosition()
{
    // Create a random number generator engine
    std::random_device rd;  // Used to obtain a seed for the random number engine
    std::mt19937 gen(rd()); // Standard mersenne_twister_engine seeded with rd()

    // Create a uniform distribution for integers between 1 and 4
    std::uniform_int_distribution<> distrib(1, 4);

    // Generate a random number
    spawnIndex = distrib(gen);
    cout << "\nspawnIndex : " << spawnIndex << "\n";

    if (spawnIndex == 1)
    {
        return spawnPosition1;
    }
    else if (spawnIndex == 2)
    {
        return spawnPosition2;
    }
    else if (spawnIndex == 3)
    {
        return spawnPosition3;
    }
    else
    {
        return spawnPosition4;
    }
}

float distance(sf::Vector2f p1, sf::Vector2f p2)
{
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

float distanceWander(sf::Vector2f p1, sf::Vector2f p2)
{
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Define custom comparison function for pairs based on the second element
struct CompareSecond
{
    bool operator()(const pair<int, double> &left, const pair<int, double> &right) const
    {
        return left.second > right.second; // Min heap based on the second element
    }
};

// Attributes for room
class Room
{
public:
    int room_id;
    sf::Vector2f top_left, top_right, bottom_right, bottom_left;
    vector<sf::Vector2f> room_entry;
    int num_entries;

    Room(vector<sf::Vector2f> coordinates, int room_id, vector<sf::Vector2f> enteries)
    {
        this->top_left = coordinates[0];
        this->top_right = coordinates[1];
        this->bottom_right = coordinates[2];
        this->bottom_left = coordinates[3];
        this->room_id = room_id;
        for (auto re : enteries)
        {
            this->room_entry.push_back(re);
        }

        this->num_entries = room_entry.size();
    }
};

// Attributes for wall
class Wall : sf::RectangleShape
{
public:
    Wall(sf::Vector2f position, sf::Vector2f size, float rotation)
    {
        this->setFillColor(sf::Color::Red);
        this->setPosition(position);
        this->setSize(size);
        this->setRotation(rotation);
    }

    Wall(sf::Vector2f position, sf::Vector2f size, float rotation, sf::Color color)
    {
        this->setFillColor(color);
        this->setPosition(position);
        this->setSize(size);
        this->setRotation(rotation);
    }

    void draw(sf::RenderWindow *window)
    {
        window->draw(*this);
    }

    float get_rot()
    {
        return this->getRotation();
    }

private:
    void setPos(sf::Vector2f position)
    {
        this->setPosition(position);
    }

    sf::Vector2f get_pos()
    {
        return this->getPosition();
    }
};

class crumb : sf::CircleShape
{
public:
    crumb()
    {
        this->setRadius(2.f);
        srand(time(NULL));
        this->setFillColor(sf::Color(0, 0, 255, 255));
        this->setPosition(-100, -100);
    }

    // tell breadcrumb to render self, using current render window
    void draw(sf::RenderWindow *window)
    {
        window->draw(*this);
    }

    // set position of breadcrumb
    void drop(float x, float y)
    {
        this->setPosition(x, y);
    }

    // set position of breadcrumb
    void drop(sf::Vector2f position)
    {
        this->setPosition(position);
    }

    sf::Vector2f get()
    {
        return this->getPosition();
    }
};


bool mouseClicked = false;
// breadcrumbs
deque<crumb> breadcrumbs;
sf::Vector2f nextCrumbLocation = sf::Vector2f(defaultPosition);
int crumbCount = 0;
const int CRUMB_SIZE = 7;



struct Vector2fHash
{
    std::size_t operator()(const sf::Vector2f &v) const
    {
        // Combine the hash values of x and y
        return std::hash<float>()(v.x) ^ (std::hash<float>()(v.y) << 1);
    }
};

// Custom equality operator for sf::Vector2f
struct Vector2fEqual
{
    bool operator()(const sf::Vector2f &v1, const sf::Vector2f &v2) const
    {
        // Compare x and y components for equality
        return v1.x == v2.x && v1.y == v2.y;
    }
};

// Define vertex properties for label
struct VertexProperties
{
    std::string label;
    double x;
    double y;
};

// Define the graph type with vertex and edge properties
typedef adjacency_list<vecS, vecS, directedS, VertexProperties, property<edge_weight_t, double>> Graph;
typedef boost::graph_traits<Graph>::vertex_descriptor Vertex;
typedef property_map<Graph, vertex_index_t>::type IndexMap;
typedef boost::graph_traits<Graph>::adjacency_iterator adjacency_iterator;

// Custom property writer for vertex properties
struct VertexPropertyWriter
{
    const Graph &g;

    VertexPropertyWriter(const Graph &graph) : g(graph) {}

    template <class VertexDescriptor>
    void operator()(std::ostream &out, const VertexDescriptor &v) const
    {
        const auto &properties = boost::get(boost::vertex_bundle, g)[v];
        out << "[label=\"" << properties.label << "\", x=" << properties.x << ", y=" << properties.y << "]";
    }
};

// Custom property writer for edge properties
struct EdgePropertyWriter
{
    const Graph &g;

    EdgePropertyWriter(const Graph &graph) : g(graph) {}

    template <class EdgeDescriptor>
    void operator()(std::ostream &out, const EdgeDescriptor &e) const
    {
        out << "[weight=" << boost::get(boost::edge_weight, g)[e] << "]";
    }
};

sf::RenderWindow window(sf::VideoMode(500.f, 500.f), "Behavior Trees - Learned Decision Tree");

vector<Wall> obstacles;

const int n = 50;
int tile_size = (window.getSize().x / n);

// convert window point to graph vertex coordinates
sf::Vector2f quantize(sf::Vector2f point)
{
    double tileX = floor(point.x / tile_size);
    double tileY = floor(point.y / tile_size);

    return sf::Vector2f(tileX, tileY);
}

// convert graph vertex coordinates to window point which is the center of the tile
sf::Vector2f localize(sf::Vector2f tile)
{
    double X = (tile.x * tile_size) + (tile_size / 2.f);
    double Y = (tile.y * tile_size) + (tile_size / 2.f);

    return sf::Vector2f(X, Y);
}

sf::Vector2f calculateTopLeft(sf::Vector2f point)
{
    int halfSide = tile_size / 2;
    int topLeftX = point.x - halfSide;
    int topLeftY = point.y - halfSide;
    return sf::Vector2f(topLeftX, topLeftY);
}

int getVertexFromTile(sf::Vector2f tile, Graph g)
{
    int numVertices = num_vertices(g);

    for (int i = 0; i < numVertices; i++)
    {
        VertexProperties vp = g[i];
        // std::cout << "Vertex " << i << ": (" << vp.x << ", " << vp.y << ") Label: " << vp.label << std::endl;
        if (vp.x == tile.x && vp.y == tile.y)
        {
            return i;
        }
    }

    return -1;
}

sf::Sprite getCircle(sf::RenderTexture *renderTexture, sf::Color color)
{

    // Create a render texture
    renderTexture->create(15, 15);                // Create a 20x20 render texture
    renderTexture->clear(sf::Color::Transparent); // Clear the texture with transparent color
    // Create a circle shape
    sf::CircleShape circleShape(7.5); // Radius 10

    circleShape.setFillColor(sf::Color::Transparent);
    circleShape.setFillColor(color); // Set color to red
    // Set the position of the circle shape within the render texture
    circleShape.setPosition(0, 0); // Top-left corner of the render texture
    // circleShape.setOrigin(renderTexture->getSize().x / 2, renderTexture->getSize().y / 2);
    // Draw the circle shape onto the render texture
    renderTexture->draw(circleShape);
    // End drawing on the render texture
    renderTexture->display();
    // Create a sprite using the render texture's texture
    sf::Sprite circleSprite(renderTexture->getTexture());
    // circleSprite.setOrigin(circleSprite.getLocalBounds().width / 2.f, circleSprite.getLocalBounds().height / 2.f);

    return circleSprite;
}

sf::Sprite getRectTarget(sf::RenderTexture *renderTexture2, sf::Color color = sf::Color::Green)
{

    // Create a render texture
    renderTexture2->create(8.f, 8.f);              // Create a 20x20 render texture
    renderTexture2->clear(sf::Color::Transparent); // Clear the texture with transparent color
    // Create a rect shape
    sf::RectangleShape rect(sf::Vector2f(8.f, 8.f));

    // rect.setFillColor(sf::Color::Transparent);
    rect.setFillColor(color); // Set color to red

    rect.setPosition(0, 0);

    renderTexture2->draw(rect);
    renderTexture2->display();

    sf::Sprite RectSprite(renderTexture2->getTexture());

    return RectSprite;
}

void getTexture(sf::RenderTexture *renderTexture, sf::Color color)
{
    // Create a render texture
    renderTexture->create(15, 15);                // Create a 20x20 render texture
    renderTexture->clear(sf::Color::Transparent); // Clear the texture with transparent color
    // Create a circle shape
    sf::CircleShape circleShape(7.5); // Radius 10

    circleShape.setFillColor(sf::Color::Transparent);
    circleShape.setFillColor(color); // Set color to red
    // Set the position of the circle shape within the render texture
    circleShape.setPosition(0, 0); // Top-left corner of the render texture
    // circleShape.setOrigin(renderTexture->getSize().x / 2, renderTexture->getSize().y / 2);
    // Draw the circle shape onto the render texture
    renderTexture->draw(circleShape);
    // End drawing on the render texture
    renderTexture->display();
    // Create a sprite using the render texture's texture
    // sf::Sprite circleSprite(renderTexture->getTexture());
}

class DecisionNode
{
public:
    int id;
    int value;
    DecisionNode *left;
    DecisionNode *right;

    DecisionNode()
    {
        this->right = nullptr;
        this->left = nullptr;
        this->id = 0;
        this->value = -1;
    }

    DecisionNode(int id)
    {
        this->right = nullptr;
        this->left = nullptr;
        this->id = id;
    }

    DecisionNode(int id, int x)
    {
        this->right = nullptr;
        this->left = nullptr;
        this->id = id;
        this->value = x;
    }

    DecisionNode(int id, int x, DecisionNode *left, DecisionNode *right)
    {
        this->right = right;
        this->left = left;
        this->id = id;
        this->value = x;
    }

    void setLeft(DecisionNode *leftNode)
    {
        left = leftNode;
    }

    void setRight(DecisionNode *rightNode)
    {
        right = rightNode;
    }
};

// createa and return the head of decision tree
DecisionNode *getDecisionTreeHead()
{

    DecisionNode *head = new DecisionNode(1, 0);    // Distance <= 100?
    DecisionNode *node2 = new DecisionNode(2, 1);   // Velocity >= 35
    DecisionNode *node3 = new DecisionNode(3, 3);   // Target Reached?
    DecisionNode *node4 = new DecisionNode(4);   // 3-chanage to default color
    DecisionNode *node5 = new DecisionNode(5);   // 2-change to purple color
    DecisionNode *node6 = new DecisionNode(6);   // 1-change to cyan color
    DecisionNode *node7 = new DecisionNode(7, 2);   // Limit Exceeded?
    DecisionNode *node8 = new DecisionNode(8, 4);   // Room Even?
    DecisionNode *node9 = new DecisionNode(9);   // 6-Reset Game
    DecisionNode *node10 = new DecisionNode(10); // 5-Victory Script 1
    DecisionNode *node11 = new DecisionNode(11); // 4-Victory Script 2

    head->left = node2;
    head->right = node3;

    node2->left = node4;
    node2->right = node5;

    node3->left = node6;
    node3->right = node7;

    node7->left = node8;
    node7->right = node9;

    node8->left = node10;
    node8->right = node11;

    return head;
}

int manhattanDistance(int x1, int y1, int x2, int y2)
{
    return std::abs(x2 - x1) + std::abs(y2 - y1);
}

int getCurrentRoom(sf::Vector2f spritePosition)
{
    if (spritePosition.x >= 0 && spritePosition.x <= 215 && spritePosition.y >= 0 && spritePosition.y <= 255)
    {
        return 1;
    }
    else if (spritePosition.x >= 216 && spritePosition.x <= 500 && spritePosition.y >= 0 && spritePosition.y <= 255)
    {
        return 2;
    }
    else if (spritePosition.x >= 0 && spritePosition.x <= 265 && spritePosition.y >= 256 && spritePosition.y <= 500)
    {
        return 3;
    }
    else if (spritePosition.x >= 267 && spritePosition.x <= 500 && spritePosition.y >= 256 && spritePosition.y <= 500)
    {
        return 4;
    }

    return 0;
}

// function to get the state of the env respective to each decision Node
int *getData(DecisionNode *HEAD, KinematicData *spriteData, KinematicData *mouseData, sf::Vector2f targetPosition)
{

    //0 Distance 
    //1 Velocity
    //2 Limit
    //3 Target Reached
    //4 Room Even

    int *data = new int[5];
    
    // distance <= 35
    float distance = manhattanDistance(spriteData->getPosition().x, spriteData->getPosition().y, targetPosition.x, targetPosition.y);
    if (distance <= 100)
    {
        data[0] = 1;
    }
    else
    {
        data[0] = 0;
    }

    // max velocity = 35
    float currVelocity = positionMatching.vectorLength(spriteData->velocity);
    if (currVelocity >= 11)
    {
        data[1] = 1;
    }
    else
    {
        data[1] = 0;
    }


    //limit exceeded
    if(eatenSoFar >= limit){
        data[2] = 1;
    }
    else{
        data[2] = 0;
    }


    // target reached
    float dd = manhattanDistance(spriteData->getPosition().x, spriteData->getPosition().y, mouseData->getPosition().x, mouseData->getPosition().y);
    if (dd <= 14){
        data[3] = 1;
    }
    else{
        data[3] = 0;
    }


    // room even
    int roomNo = getCurrentRoom(spriteData->getPosition());
    if (roomNo % 2 == 0)
    {
        data[4] = 1;
    }
    else
    {
        data[4] = 0;
    }

    return data;
}

// get decision from deicison tree
int getDecision(DecisionNode *HEAD, KinematicData *spriteData, KinematicData *mouseData, sf::Vector2f targetPosition)
{

    int *data = getData(HEAD, spriteData, mouseData, targetPosition);

    while (HEAD->left != nullptr && HEAD->right != nullptr)
    {
        int id = HEAD->value;
        if (data[id] == 1)
        {
            HEAD = HEAD->right;
        }
        else
        {
            HEAD = HEAD->left;
        }
    }

    return HEAD->id;
}


vector<int> astar(Graph &g, int sourceVertex, int targetVertex, int numVertices)
{

    // cout<<"\n"<<sourceVertex<<"("<<g[sourceVertex].label<<") ==> "<<targetVertex<<"("<<g[targetVertex].label<<")\n";

    vector<bool> visited(numVertices, false);
    vector<double> dist(numVertices, numeric_limits<double>::infinity());
    vector<double> heuristic(numVertices);
    vector<int> parent(numVertices, -1);

    int maxFringe = 1;
    int maxFill = 0;

    // Calculate heuristic for each node (in this case, Euclidean distance to the target)
    for (int i = 0; i < numVertices; ++i)
    {
        heuristic[i] = manhattanDistance(g[i].x, g[i].y, g[targetVertex].x, g[targetVertex].y);
        // cout<<"heuristic["<<i<<"] : "<<heuristic[i]<<"\n";
    }

    // cout<<"\n";

    priority_queue<pair<int, double>, vector<pair<int, double>>, CompareSecond> pq; // fringe

    dist[sourceVertex] = 0;

    pq.push(make_pair(sourceVertex, (dist[sourceVertex] + heuristic[sourceVertex])));

    while (!pq.empty())
    {
        int u = pq.top().first;
        int d = pq.top().second;
        pq.pop();
        maxFill++;

        if (u == targetVertex) // Target reached
            break;

        if (visited[u])
            continue;
        visited[u] = true;

        Graph::out_edge_iterator ei, ei_end;
        for (tie(ei, ei_end) = out_edges(vertex(u, g), g); ei != ei_end; ++ei)
        {
            Vertex s = source(*ei, g);
            Vertex v = target(*ei, g);
            double weight = get(edge_weight_t(), g, *ei);

            if (!visited[v] && dist[u] != numeric_limits<double>::infinity() && dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                pq.push(make_pair(v, (dist[v] + heuristic[v])));
                parent[v] = u;
                maxFringe++;
            }
        }
    }

    stack<int> myStack;

    // cout<<"\nparent chain : ";
    int t = targetVertex;
    while (true)
    {
        // cout<<t<<"("<<heuristic[t]<<") "<<" <- ";
        if (parent[t] != -1)
        {
            myStack.push(t);
        }

        int p = parent[t];
        t = p;
        if (t == -1)
        {
            break;
        }
    }

    std::vector<int> res;

    // Copy elements from the stack to the vector
    while (!myStack.empty())
    {
        res.push_back(myStack.top());
        myStack.pop();
    }

    // cout<<"\n";
    // cout<<"Max Fringe Size (Open List yet to be visited): "<<maxFringe<<"\n";
    // cout<<"Max Fill size (Closed List already visited and shortest distance found) : "<<maxFill<<"\n";

    return res;
}

// creating graph
Graph g;

void seek_move(sf::RenderWindow *window, KinematicData *spriteData, KinematicData *finalMouseData, KinematicData *targetData, bool &targetReached, sf::Vector2f targetPosition)
{

    // cout<<"\n\n    ENV Data : \n";
    // cout << node1.distance100 << "," << node1.velocity35 << "+," << node1.islimitExceeded << "," << node1.targetReachedOrNot << "," << node1.isRoomEven << "\n";

    // node1.run(&*spriteData, &*targetData, targetPosition);

    // window->clear(sf::Color::White);

    // Get acceleration linear and angular
    SteeringOutput linearOutput = positionMatching.computeSteering(spriteData, targetData);
    SteeringOutput angularOutput = orientationMatching.computeSteering(spriteData, targetData);

    // int decision = getDecision(HEAD, spriteData, targetData, targetPosition);
    // cout << "===> Decision : " << decision << "\n\n";
    // executeDecision(decision, &*spriteData, &*targetData, &*window, targetReached);

    // linearOutput.getLinear()
    if (linearOutput.getLinear() == sf::Vector2f(0.0f, 0.0f))
    {
        targetReached = true;
        cout << "\ntargetReached : True\n";
        return;
    }

    SteeringOutput steeringOutput;
    steeringOutput.linear = linearOutput.getLinear();    // sf::Vector2f(0.0f, 0.0f);//linearOutput.getLinear();
    steeringOutput.angular = angularOutput.getAngular(); // angularOutput.getAngular();

    // calculate the time elapsed since last frame
    sf::Time deltaTimeClock = deltaClockSM.restart();
    float deltaTime = deltaTimeClock.asSeconds();

    // update sprite velocity and angular rotation to match target(mouse) using steering output
    spriteData->updateSpriteBySteeringOutput(steeringOutput, deltaTime);

    // update sprite postion and orientation
    spriteData->updateSpritePositionOrientation(deltaTime);

    // Breadcrumb logic
    if (sqrt(pow(spriteData->getPosition().x - nextCrumbLocation.x, 2.0) + pow(spriteData->getPosition().y - nextCrumbLocation.y, 2.0)) > 25)
    {
        crumb c;
        c.drop(nextCrumbLocation);
        nextCrumbLocation = spriteData->getPosition();

        if (crumbCount > CRUMB_SIZE)
        {
            breadcrumbs.pop_front();
            breadcrumbs.push_back(c);
        }
        else
        {
            breadcrumbs.push_back(c);
        }

        crumbCount++;
    }

    window->clear(sf::Color::White);

    for (auto x : breadcrumbs)
    {
        x.draw(window);
    }
    for (Wall ww : obstacles)
    {
        ww.draw(window);
    }

    window->draw(finalMouseData->getSprite());

    window->draw(spriteData->getSprite());

    window->display();
}

void loadGraph()
{
    // typedef boost::graph_traits<Graph>::adjacency_iterator adjacency_iterator;

    //  loading the graph
    std::ifstream file("graph.dot");

    if (!file.is_open())
    {
        std::cerr << "Error opening file for reading!" << std::endl;
        return;
    }

    boost::dynamic_properties dp(boost::ignore_other_properties);
    dp.property("label", boost::get(&VertexProperties::label, g));
    dp.property("x", boost::get(&VertexProperties::x, g));
    dp.property("y", boost::get(&VertexProperties::y, g));
    dp.property("weight", boost::get(boost::edge_weight, g));
    boost::read_graphviz(file, g, dp);

    file.close();
}

void removeAllAdjacentEdges(int curr_vertex)
{
    typedef boost::graph_traits<Graph>::adjacency_iterator adjacency_iterator;

    // remove all associated edges from this vertex to all and all vertices to this vertex as this tile will be the object
    // and the sprite can not reach this tile.

    std::pair<adjacency_iterator, adjacency_iterator> adjacentVertices = boost::adjacent_vertices(curr_vertex, g);

    // Iterate over the adjacent vertices and access corresponding edges
    for (auto it = adjacentVertices.first; it != adjacentVertices.second; ++it)
    {
        // Access the edge between vertex 'curr_vertex' and its neighbor (*it)
        std::pair<boost::graph_traits<Graph>::edge_descriptor, bool> edge = boost::edge(curr_vertex, *it, g);

        // Check if the edge exists
        if (edge.second)
        {
            // Access source, target, and weight of the edge
            Vertex s = boost::source(edge.first, g);
            Vertex t = boost::target(edge.first, g);

            remove_edge(s, t, g);
            remove_edge(t, s, g);
        }
    }
}

void getShark(KinematicData &spriteData, string color, sf::Texture &texture, bool reset = false)
{
    string image_name = "shark" + color + ".png";

    if (!texture.loadFromFile(image_name))
    {
        std::cout << "Error loading the texture!" << std::endl;
        return;
    }
}


// change behavior according to decision
void executeDecision(sf::RenderWindow *window, int decision, KinematicData *spriteData, KinematicData *mouseData, sf::Vector2f targetPosition)
{
    switch (decision)
    {
    case 4:
    {
        getShark(*spriteData, "-grey", texture);

        double mx = mouseData->getPosition().x;
        double my = mouseData->getPosition().y;

        sf::Vector2f target_tile = quantize(sf::Vector2f(mx, my)); // get the tile (x,y) where the mouse was clicked

        int target_vertex = getVertexFromTile(target_tile, g); // get the vertex number of the tile
        sf::Vector2f target_tile_center_point = localize(target_tile);

        double x = spriteData->getPosition().x;
        double y = spriteData->getPosition().y;

        sf::Vector2f source_tile = quantize(sf::Vector2f(x, y));
        int source_vertex = getVertexFromTile(source_tile, g);
        sf::Vector2f source_tile_center_point = localize(source_tile);

        vector<int> parent_path = astar(g, source_vertex, target_vertex, num_vertices(g));

        int t;
        if (parent_path.size() == 0)
        {
            break;
        }
        else if (parent_path.size() == 1)
        {
            ;
            t = parent_path[0];
        }
        else
        {
            t = parent_path[1];
        }

        sf::Vector2f curr_target_tile = sf::Vector2f(g[t].x, g[t].y);   // tile coordinates
        sf::Vector2f curr_target_position = localize(curr_target_tile); // tile center point coordinates

        KinematicData targetData;
        targetData.setOrientation(0.f);
        targetData.setRotation(0.f);
        targetData.setPosition(curr_target_position);

        bool targetReached = false;
        deltaClockSM.restart();

        while (targetReached == false)
        {
            if (distanceWander(mouseData->getPosition(), wanderPoint) <= wanderOffset)
            {
                // cout<<"\n\nSpawnIndex :  "<<spawnIndex<<"\n";

                if (spawnIndex == 1)
                {
                    wanderPoint = sf::Vector2f(rand() % 180, rand() % 205);
                    if (wanderPoint.y <= 50)
                    {
                        wanderPoint.y = 50.f;
                    }
                    if (wanderPoint.x <= 50)
                    {
                        wanderPoint.x = 50;
                    }
                }
                else if (spawnIndex == 2)
                {
                    wanderPoint = sf::Vector2f(rand() % 460, rand() % 205);
                    if (wanderPoint.y <= 50)
                    {
                        wanderPoint.y = 50;
                    }
                    if (wanderPoint.x <= 340)
                    {
                        wanderPoint.x = 340.f;
                    }
                }
                else if (spawnIndex == 3)
                {

                    wanderPoint = sf::Vector2f(rand() % 180, rand() % 380);
                    if (wanderPoint.y <= 325)
                    {
                        wanderPoint.y = 325;
                    }
                    if (wanderPoint.x <= 50)
                    {
                        wanderPoint.x = 50.f;
                    }
                }
                else
                {

                    wanderPoint = sf::Vector2f(rand() % 460, rand() % 380);
                    if (wanderPoint.y <= 290)
                    {
                        wanderPoint.y = 290;
                    }
                    if (wanderPoint.x <= 320)
                    {
                        wanderPoint.x = 320.f;
                    }
                }
            }
            KinematicData targetWanderData;
            targetWanderData.setOrientation(0.f);
            targetWanderData.setPosition(wanderPoint);
            targetWanderData.setVelocity(sf::Vector2f(0.f, 0.f));
            targetWanderData.setRotation(0.f);

            SteeringOutput steeringOutput = wander.computeSteering(mouseData, &targetWanderData);

            sf::Time deltaTimeClockWander = deltaClockWander.restart();
            float deltaTimeWander = deltaTimeClockWander.asSeconds() / 10;

            // update sprite velocity and angular rotation to match target(mouse) using steering output
            mouseData->updateSpriteBySteeringOutput(steeringOutput, deltaTimeWander);

            // update sprite postion and orientation
            mouseData->updateSpritePositionOrientation(deltaTimeWander);



            seek_move(window, spriteData, mouseData, &targetData, targetReached, target_tile_center_point);
        }

        break;
    }
    case 5:
    {
        getShark(*spriteData, "-purple", texture);

        double mx = mouseData->getPosition().x;
        double my = mouseData->getPosition().y;

        sf::Vector2f target_tile = quantize(sf::Vector2f(mx, my)); // get the tile (x,y) where the mouse was clicked

        int target_vertex = getVertexFromTile(target_tile, g); // get the vertex number of the tile
        sf::Vector2f target_tile_center_point = localize(target_tile);

        double x = spriteData->getPosition().x;
        double y = spriteData->getPosition().y;

        sf::Vector2f source_tile = quantize(sf::Vector2f(x, y));
        int source_vertex = getVertexFromTile(source_tile, g);
        sf::Vector2f source_tile_center_point = localize(source_tile);

        vector<int> parent_path = astar(g, source_vertex, target_vertex, num_vertices(g));

        int t;
        if (parent_path.size() == 0)
        {
            break;
        }
        else if (parent_path.size() == 1)
        {
            ;
            t = parent_path[0];
        }
        else
        {
            t = parent_path[1];
        }

        sf::Vector2f curr_target_tile = sf::Vector2f(g[t].x, g[t].y);   // tile coordinates
        sf::Vector2f curr_target_position = localize(curr_target_tile); // tile center point coordinates

        KinematicData targetData;
        targetData.setOrientation(0.f);
        targetData.setRotation(0.f);
        targetData.setPosition(curr_target_position);

        bool targetReached = false;
        deltaClockSM.restart();

        while (targetReached == false)
        {
            if (distanceWander(mouseData->getPosition(), wanderPoint) <= wanderOffset)
            {
                // cout<<"\n\nSpawnIndex :  "<<spawnIndex<<"\n";

                if (spawnIndex == 1)
                {
                    wanderPoint = sf::Vector2f(rand() % 180, rand() % 205);
                    if (wanderPoint.y <= 50)
                    {
                        wanderPoint.y = 50.f;
                    }
                    if (wanderPoint.x <= 50)
                    {
                        wanderPoint.x = 50;
                    }
                }
                else if (spawnIndex == 2)
                {
                    wanderPoint = sf::Vector2f(rand() % 460, rand() % 205);
                    if (wanderPoint.y <= 50)
                    {
                        wanderPoint.y = 50;
                    }
                    if (wanderPoint.x <= 340)
                    {
                        wanderPoint.x = 340.f;
                    }
                }
                else if (spawnIndex == 3)
                {

                    wanderPoint = sf::Vector2f(rand() % 180, rand() % 380);
                    if (wanderPoint.y <= 325)
                    {
                        wanderPoint.y = 325;
                    }
                    if (wanderPoint.x <= 50)
                    {
                        wanderPoint.x = 50.f;
                    }
                }
                else
                {

                    wanderPoint = sf::Vector2f(rand() % 460, rand() % 380);
                    if (wanderPoint.y <= 290)
                    {
                        wanderPoint.y = 290;
                    }
                    if (wanderPoint.x <= 320)
                    {
                        wanderPoint.x = 320.f;
                    }
                }
            }
            KinematicData targetWanderData;
            targetWanderData.setOrientation(0.f);
            targetWanderData.setPosition(wanderPoint);
            targetWanderData.setVelocity(sf::Vector2f(0.f, 0.f));
            targetWanderData.setRotation(0.f);

            SteeringOutput steeringOutput = wander.computeSteering(mouseData, &targetWanderData);

            sf::Time deltaTimeClockWander = deltaClockWander.restart();
            float deltaTimeWander = deltaTimeClockWander.asSeconds() / 10;

            // update sprite velocity and angular rotation to match target(mouse) using steering output
            mouseData->updateSpriteBySteeringOutput(steeringOutput, deltaTimeWander);

            // update sprite postion and orientation
            mouseData->updateSpritePositionOrientation(deltaTimeWander);



            seek_move(window, spriteData, mouseData, &targetData, targetReached, target_tile_center_point);
        }

        break;
    }
    case 6:
    {
        getShark(*spriteData, "-cyan", texture);

        double mx = mouseData->getPosition().x;
        double my = mouseData->getPosition().y;

        sf::Vector2f target_tile = quantize(sf::Vector2f(mx, my)); // get the tile (x,y) where the mouse was clicked

        int target_vertex = getVertexFromTile(target_tile, g); // get the vertex number of the tile
        sf::Vector2f target_tile_center_point = localize(target_tile);

        double x = spriteData->getPosition().x;
        double y = spriteData->getPosition().y;

        sf::Vector2f source_tile = quantize(sf::Vector2f(x, y));
        int source_vertex = getVertexFromTile(source_tile, g);
        sf::Vector2f source_tile_center_point = localize(source_tile);

        vector<int> parent_path = astar(g, source_vertex, target_vertex, num_vertices(g));

        int t;
        if (parent_path.size() == 0)
        {
            break;
        }
        else if (parent_path.size() == 1)
        {
            ;
            t = parent_path[0];
        }
        else
        {
            t = parent_path[1];
        }

        sf::Vector2f curr_target_tile = sf::Vector2f(g[t].x, g[t].y);   // tile coordinates
        sf::Vector2f curr_target_position = localize(curr_target_tile); // tile center point coordinates

        KinematicData targetData;
        targetData.setOrientation(0.f);
        targetData.setRotation(0.f);
        targetData.setPosition(curr_target_position);

        bool targetReached = false;
        deltaClockSM.restart();

        while (targetReached == false)
        {
            if (distanceWander(mouseData->getPosition(), wanderPoint) <= wanderOffset)
            {
                // cout<<"\n\nSpawnIndex :  "<<spawnIndex<<"\n";

                if (spawnIndex == 1)
                {
                    wanderPoint = sf::Vector2f(rand() % 180, rand() % 205);
                    if (wanderPoint.y <= 50)
                    {
                        wanderPoint.y = 50.f;
                    }
                    if (wanderPoint.x <= 50)
                    {
                        wanderPoint.x = 50;
                    }
                }
                else if (spawnIndex == 2)
                {
                    wanderPoint = sf::Vector2f(rand() % 460, rand() % 205);
                    if (wanderPoint.y <= 50)
                    {
                        wanderPoint.y = 50;
                    }
                    if (wanderPoint.x <= 340)
                    {
                        wanderPoint.x = 340.f;
                    }
                }
                else if (spawnIndex == 3)
                {

                    wanderPoint = sf::Vector2f(rand() % 180, rand() % 380);
                    if (wanderPoint.y <= 325)
                    {
                        wanderPoint.y = 325;
                    }
                    if (wanderPoint.x <= 50)
                    {
                        wanderPoint.x = 50.f;
                    }
                }
                else
                {

                    wanderPoint = sf::Vector2f(rand() % 460, rand() % 380);
                    if (wanderPoint.y <= 290)
                    {
                        wanderPoint.y = 290;
                    }
                    if (wanderPoint.x <= 320)
                    {
                        wanderPoint.x = 320.f;
                    }
                }
            }
            KinematicData targetWanderData;
            targetWanderData.setOrientation(0.f);
            targetWanderData.setPosition(wanderPoint);
            targetWanderData.setVelocity(sf::Vector2f(0.f, 0.f));
            targetWanderData.setRotation(0.f);

            SteeringOutput steeringOutput = wander.computeSteering(mouseData, &targetWanderData);

            sf::Time deltaTimeClockWander = deltaClockWander.restart();
            float deltaTimeWander = deltaTimeClockWander.asSeconds() / 10;

            // update sprite velocity and angular rotation to match target(mouse) using steering output
            mouseData->updateSpriteBySteeringOutput(steeringOutput, deltaTimeWander);

            // update sprite postion and orientation
            mouseData->updateSpritePositionOrientation(deltaTimeWander);



            seek_move(window, spriteData, mouseData, &targetData, targetReached, target_tile_center_point);
        }

        break;
    }
    
    case 9:
    {
        // reset game
        spriteData->sprite.setPosition(defaultPosition);
        spriteData->setPosition(defaultPosition);
        getShark(*spriteData, "-grey", texture, true);

        mouseData->sprite.setTexture(textureTarget);
        wanderPoint = getSpawnPosition();
        mouseData->setPosition(wanderPoint);

        breadcrumbs.clear();
        nextCrumbLocation = sf::Vector2f(0.f, 0.f);
        crumbCount = 0;

        break;
    }
    
    case 10:
    {
        eatenSoFar++;
        int count = 0;
        while (true)
        {
            if (count >= 15)
            {
                break;
            }

            // window->clear(sf::Color::White);

            if (count % 2 == 0)
            {
                getShark(*spriteData, "-green", texture);
            }
            else
            {
                getShark(*spriteData, "-red", texture);
            }

            window->clear(sf::Color::White);

            window->draw(spriteData->getSprite());

            window->display();

            // sleep for one second
            sf::sleep(sf::milliseconds(200));

            count++;
        }

        spriteData->sprite.setPosition(defaultPosition);
        spriteData->setPosition(defaultPosition);
        getShark(*spriteData, "-grey", texture, true);

        // reset target
        mouseData->sprite.setTexture(textureTarget);
        wanderPoint = getSpawnPosition();
        mouseData->setPosition(wanderPoint);
        // mouseData->sprite.setPosition(sf::Vector2f(25.f, 25.f));

        breadcrumbs.clear();
        nextCrumbLocation = sf::Vector2f(0.f, 0.f);
        crumbCount = 0;

        break;
    }
    
    case 11:
    {
        eatenSoFar++;
        const float totalRotation = 360.f;                    // Total rotation angle
        const int numFrames = 5;                              // Number of frames for the animation
        const float rotationStep = totalRotation / numFrames; // Rotation angle for each frame

        // while (spriteData->sprite.getRotation() != 355.f)
        for (int i = 0; i < rotationStep; i++)
        {
            // Rotate the sprite
            // spriteData->setRotation(rotationStep);
            spriteData->sprite.rotate(5.f);

            // Clear the window
            window->clear(sf::Color::White);

            // Draw the rotated sprite
            window->draw(spriteData->sprite);

            // Display the window
            window->display();

            // Pause for a short duration to observe the rotation
            sf::sleep(sf::milliseconds(20)); // Adjust the duration as needed (1000 ms / 60 frames)
        }

        //reset game env
        spriteData->sprite.setPosition(defaultPosition);
        spriteData->setPosition(defaultPosition);
        getShark(*spriteData, "-grey", texture, true);

        mouseData->sprite.setTexture(textureTarget);
        wanderPoint = getSpawnPosition();
        mouseData->setPosition(wanderPoint);
        // mouseData->sprite.setPosition(sf::Vector2f(25.f, 25.f));

        breadcrumbs.clear();
        nextCrumbLocation = sf::Vector2f(0.f, 0.f);
        crumbCount = 0;

        break;
    }


    default:
        cout << "\n\nDEFAULT CASE\n\n";
        
        break;
    }
}


int main()
{

    // typedef boost::graph_traits<Graph>::adjacency_iterator adjacency_iterator;

    // filling the graph g
    loadGraph();

    /// loading obstacles
    int numVertices = num_vertices(g);
    std::cout << "Total Vertices : " << numVertices << "\n";

    sf::Color wallColor = sf::Color::White;

    // adding transparent wall aroung obstacle wall
    for (int i = 0; i < numVertices; i++)
    {
        VertexProperties vp = g[i];
        if (vp.label == "obstacle")
        {
            // std::cout << "Obstacles Vertex " << i << ": (" << vp.x << ", " << vp.y << ") Label: " << vp.label << std::endl;

            sf::Vector2f obs_tile(vp.x, vp.y);
            sf::Vector2f obs_tile_center_point = localize(obs_tile);
            sf::Vector2f top_left_point = calculateTopLeft(obs_tile_center_point);
            // Wall w(top_left_point, sf::Vector2f(tile_size, tile_size), 0.f);

            // add a transparent wall aroung the obstacle so that the sprite does not overlap the obstacle wall
            if (top_left_point.x - 10 >= 0)
            {
                // left tile
                sf::Vector2f leftTileTopLeftPoint = sf::Vector2f(top_left_point.x - 10, top_left_point.y);
                Wall wleft(leftTileTopLeftPoint, sf::Vector2f(tile_size, tile_size), 0.f, wallColor);

                int xx = vp.x - 1;
                int yy = vp.y;

                int curr_vertex = -1;

                for (int vv = 0; vv < numVertices; vv++)
                {
                    if (g[vv].x == xx && g[vv].y == yy)
                    {
                        curr_vertex = vv;
                        break;
                    }
                }

                // remove all associated edges from this vertex to all and all vertices to this vertex as this tile will be the object
                // and the sprite can not reach this tile.

                removeAllAdjacentEdges(curr_vertex);

                obstacles.push_back(wleft);
            }
            if (top_left_point.y - 10 >= 0)
            {
                // up tile
                sf::Vector2f upTileTopLeftPoint = sf::Vector2f(top_left_point.x, top_left_point.y - 10);
                Wall wup(upTileTopLeftPoint, sf::Vector2f(tile_size, tile_size), 0.f, wallColor);

                int xx = vp.x;
                int yy = vp.y - 1;

                int curr_vertex = -1;

                for (int vv = 0; vv < numVertices; vv++)
                {
                    if (g[vv].x == xx && g[vv].y == yy)
                    {
                        curr_vertex = vv;
                        break;
                    }
                }

                // remove all associated edges from this vertex to all and all vertices to this vertex as this tile will be the object
                // and the sprite can not reach this tile.

                removeAllAdjacentEdges(curr_vertex);

                obstacles.push_back(wup);
            }
            if (top_left_point.x + 10 < window.getSize().x)
            {
                // right tile
                sf::Vector2f rightTileTopLeftPoint = sf::Vector2f(top_left_point.x + 10, top_left_point.y);
                Wall wright(rightTileTopLeftPoint, sf::Vector2f(tile_size, tile_size), 0.f, wallColor);

                int xx = vp.x + 1;
                int yy = vp.y;

                int curr_vertex = -1;

                for (int vv = 0; vv < numVertices; vv++)
                {
                    if (g[vv].x == xx && g[vv].y == yy)
                    {
                        curr_vertex = vv;
                        break;
                    }
                }

                // remove all associated edges from this vertex to all and all vertices to this vertex as this tile will be the object
                // and the sprite can not reach this tile.

                removeAllAdjacentEdges(curr_vertex);

                obstacles.push_back(wright);
            }
            if (top_left_point.y + 10 < window.getSize().y)
            {
                // down tile
                sf::Vector2f downTileTopLeftPoint = sf::Vector2f(top_left_point.x, top_left_point.y + 10);
                Wall wdown(downTileTopLeftPoint, sf::Vector2f(tile_size, tile_size), 0.f, wallColor);

                int xx = vp.x;
                int yy = vp.y + 1;

                int curr_vertex = -1;

                for (int vv = 0; vv < numVertices; vv++)
                {
                    if (g[vv].x == xx && g[vv].y == yy)
                    {
                        curr_vertex = vv;
                        break;
                    }
                }

                // remove all associated edges from this vertex to all and all vertices to this vertex as this tile will be the object
                // and the sprite can not reach this tile.

                removeAllAdjacentEdges(curr_vertex);

                obstacles.push_back(wdown);
            }

            // obstacles.push_back(w);
        }
    }

    for (int i = 0; i < numVertices; i++)
    {
        VertexProperties vp = g[i];
        if (vp.label == "obstacle")
        {
            // std::cout << "Obstacles Vertex " << i << ": (" << vp.x << ", " << vp.y << ") Label: " << vp.label << std::endl;

            sf::Vector2f obs_tile(vp.x, vp.y);
            sf::Vector2f obs_tile_center_point = localize(obs_tile);
            sf::Vector2f top_left_point = calculateTopLeft(obs_tile_center_point);
            Wall w(top_left_point, sf::Vector2f(tile_size, tile_size), 0.f);

            obstacles.push_back(w);
        }
    }

    cout << "\n\n";

    if (!texture.loadFromFile("shark-grey.png"))
    {
        std::cout << "Error loading the texture!" << std::endl;
        return -1;
    }

    // load sprite
    sf::Sprite spriteTemp;
    spriteTemp.setTexture(texture);
    spriteTemp.scale(0.015, 0.015);

    spriteTemp.setPosition(defaultPosition);
    spriteTemp.setOrigin(spriteTemp.getLocalBounds().width / 2, spriteTemp.getLocalBounds().height / 2);
    sf::FloatRect bounds = spriteTemp.getLocalBounds();

    // initialize sprite data
    KinematicData spriteData(spriteTemp);
    spriteData.setPosition(spriteTemp.getPosition());
    spriteData.setVelocity(sf::Vector2f(0.f, 0.f));
    spriteData.setOrientation(0.f); // degrees
    spriteData.setRotation(0.f);    // degrees
    // spriteData.sprite.setColor(sf::Color::Red);

    // sf::Sprite targetRectSprite = getRectTarget(&renderTextureTarget, sf::Color::Blue);
    if (!textureTarget.loadFromFile("circle.png"))
    {
        std::cout << "Error loading the texture!" << std::endl;
        return -1;
    }

    // load  target sprite
    sf::Sprite spriteTarget;
    spriteTarget.setTexture(textureTarget);
    spriteTarget.setPosition(spawnPosition1);
    spriteTarget.scale(0.015, 0.015);
    float centerx = (spriteTarget.getLocalBounds().width / 2);
    float centery = (spriteTarget.getLocalBounds().height / 2);
    spriteTarget.setOrigin(sf::Vector2f(centerx, centery));

    KinematicData mouseData(spriteTarget);
    mouseData.setPosition(spriteTarget.getPosition());
    mouseData.setOrientation(0.f);
    mouseData.setRotation(0.f);

      
    deltaClock.restart();
    deltaClockSM.restart();
    deltaClockWander.restart();


    // loading the decision tree
    DecisionNode *HEAD = getDecisionTreeHead();

    while (window.isOpen())
    {

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                cout << "\n\n\nClosing....\n\n\n";
                window.close();
            }
        }

        window.clear(sf::Color::White);

        int decision = getDecision(HEAD, &spriteData, &mouseData, mouseData.getPosition());
        cout << "===> Decision : " << decision << "\n\n";
        executeDecision(&window, decision,  &spriteData, &mouseData, mouseData.getPosition());

        
        window.clear(sf::Color::White);

        for (Wall ww : obstacles)
        {
            ww.draw(&window);
        }

        window.draw(mouseData.getSprite());

        window.draw(spriteData.getSprite());

        window.display();

        
    }

    return 0;
}
