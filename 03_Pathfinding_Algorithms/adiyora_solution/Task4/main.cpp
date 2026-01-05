#include <bits/stdc++.h>
#include "includes/KinematicData.h"
#include <SFML/Graphics.hpp>
#include "includes/SteeringOutput.h"
#include "includes/SteeringBehavior.h"
#include "PositionMatching.cpp"
#include "OrientationMatching.cpp"
#include <deque>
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

float distance(sf::Vector2f p1, sf::Vector2f p2)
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

sf::RenderWindow window(sf::VideoMode(500.f, 500.f), "Pathfinding Algorithms - SFML Visualization");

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

int manhattanDistance(int x1, int y1, int x2, int y2)
{
    return std::abs(x2 - x1) + std::abs(y2 - y1);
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

// Intialize Behavior Matching class
PositionMatching positionMatching;
OrientationMatching orientationMatching;
bool mouseClicked = false;
// breadcrumbs
deque<crumb> breadcrumbs;
sf::Vector2f nextCrumbLocation = sf::Vector2f(0.f, 0.f);
int crumbCount = 0;
const int CRUMB_SIZE = 7;
sf::Clock deltaClockSM;

void seek_move(sf::RenderWindow *window, KinematicData *spriteData, KinematicData *mouseData, bool &targetReached)
{

    window->clear(sf::Color::White);

    // Get acceleration linear and angular
    SteeringOutput linearOutput = positionMatching.computeSteering(spriteData, mouseData);
    // SteeringOutput angularOutput = orientationMatching.computeSteering(spriteData, mouseData);

    // linearOutput.getLinear()
    if (linearOutput.getLinear() == sf::Vector2f(0.0f, 0.0f))
    {
        // mouseClicked = false;
        targetReached = true;
        // spriteData.setRotation(0.f);
        cout << "\ntargetReached : True\n";
        return;
    }

    SteeringOutput steeringOutput;
    steeringOutput.linear = linearOutput.getLinear(); // sf::Vector2f(0.0f, 0.0f);//linearOutput.getLinear();
    steeringOutput.angular = linearOutput.getAngular();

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

    for (auto x : breadcrumbs)
    {
        x.draw(window);
    }
    for (Wall ww : obstacles)
    {
        ww.draw(window);
    }

    window->draw(spriteData->getSprite());

    window->display();
}

int main()
{

    //  loading the graph
    std::ifstream file("graph.dot");

    if (!file.is_open())
    {
        std::cerr << "Error opening file for reading!" << std::endl;
        return 1;
    }

    typedef boost::graph_traits<Graph>::adjacency_iterator adjacency_iterator;

    boost::dynamic_properties dp(boost::ignore_other_properties);
    dp.property("label", boost::get(&VertexProperties::label, g));
    dp.property("x", boost::get(&VertexProperties::x, g));
    dp.property("y", boost::get(&VertexProperties::y, g));
    dp.property("weight", boost::get(boost::edge_weight, g));
    boost::read_graphviz(file, g, dp);

    file.close();

    /// loading obstacles
    int numVertices = num_vertices(g);
    cout << "Total Vertices : " << numVertices << "\n";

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

    cout<<"\n\n";

    // load texture
    sf::Texture texture;
    if (!texture.loadFromFile("circle.png"))
    {
        std::cout << "Error loading the texture!" << std::endl;
        return -1;
    }

    // load sprite
    sf::Sprite spriteTemp;
    spriteTemp.setTexture(texture);
    spriteTemp.scale(0.02, 0.02);
    spriteTemp.setPosition(sf::Vector2f(11.f, 11.f));
    sf::FloatRect bounds = spriteTemp.getLocalBounds();

    // initialize sprite data
    KinematicData spriteData(spriteTemp);
    spriteData.setPosition(spriteTemp.getPosition());
    spriteData.setVelocity(sf::Vector2f(0.f, 0.f));
    spriteData.setOrientation(0.f); // degrees
    spriteData.setRotation(0.f);    // degrees

    KinematicData mouseData;
    mouseData.setOrientation(0.f);
    mouseData.setRotation(0.f);

    // breadcrumbs
    deque<crumb> breadcrumbs;
    sf::Vector2f nextCrumbLocation = sf::Vector2f(0.f, 0.f);
    int crumbCount = 0;
    const int CRUMB_SIZE = 5;

    sf::Clock deltaClock;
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

            if (event.type == sf::Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == sf::Mouse::Left)
                {
                    sf::Vector2f mousePosition = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
                    mouseData.setPosition(mousePosition);
                    mouseClicked = true;
                    deltaClock.restart();
                }
            }
        }

        window.clear(sf::Color::White);

        if (mouseClicked)
        {

            breadcrumbs.clear();

            cout << "\n\nMouse Clicked : " << mouseData.getPosition().x << ", " << mouseData.getPosition().y << "\n\n";

            double mx = mouseData.getPosition().x;
            double my = mouseData.getPosition().y;

            sf::Vector2f target_tile = quantize(sf::Vector2f(mx, my)); // get the tile (x,y) where the mouse was clicked

            int target_vertex = getVertexFromTile(target_tile, g); // get the vertex number of the tile
            sf::Vector2f target_tile_center_point = localize(target_tile);

            cout << "\n\nCurrent Sprite position : " << spriteData.getPosition().x << ", " << spriteData.getPosition().y << "\n\n";

            double x = spriteData.getPosition().x;
            double y = spriteData.getPosition().y;

            sf::Vector2f source_tile = quantize(sf::Vector2f(x, y));
            int source_vertex = getVertexFromTile(source_tile, g);
            sf::Vector2f source_tile_center_point = localize(source_tile);

            cout << "Source Vertex : " << source_vertex << "   target Vertex : " << target_vertex << "\n\n";
            cout << "Source Tile  : " << source_tile.x << ", " << source_tile.y << "   target Tile  : " << target_tile.x << ", " << target_tile.y << "\n\n";
            cout << "Source Tile Center : " << source_tile_center_point.x << ", " << source_tile_center_point.y << "   target Tile Center : " << target_tile_center_point.x << ", " << target_tile_center_point.y << "\n\n";

            vector<int> parent_path = astar(g, source_vertex, target_vertex, num_vertices(g));

            if (parent_path.size() != 0)
            {
                parent_path.push_back(target_vertex);
            }

            // print the path
            cout << "\n\nFull Path : \n\n";
            for (int p : parent_path)
            {
                cout << "\nvertex p : " << p << "\n";
            }

            // sf::Vector2f curr_sprite_position = spriteData.getPosition();

            cout << "Path : \n\n";
            for (int p : parent_path)
            {
                cout << "\nvertex p* : " << p << "\n";

                sf::Vector2f curr_target_tile = sf::Vector2f(g[p].x, g[p].y);   // tile coordinates
                sf::Vector2f curr_target_position = localize(curr_target_tile); // tile center point coordinates

                cout << "Curr target position : " << curr_target_position.x << ", " << curr_target_position.y << "\n\n";

                KinematicData targetData;
                targetData.setOrientation(0.f);
                targetData.setRotation(0.f);
                targetData.setPosition(curr_target_position);

                bool targetReached = false;
                deltaClockSM.restart();
                while (targetReached == false)
                {
                    seek_move(&window, &spriteData, &targetData, targetReached);
                }

                // sf::sleep(sf::seconds(1));

                // spriteData.setPosition(curr_target_position);

                window.draw(spriteData.getSprite());
                window.display();
            }

            mouseClicked = false;
            breadcrumbs.clear();
            cout << "\nMouse Clicked = False\n\n";

        } // if clicked

        for (Wall ww : obstacles)
        {
            ww.draw(&window);
        }

        window.draw(spriteData.getSprite());

        window.display();
    }

    return 0;
}
