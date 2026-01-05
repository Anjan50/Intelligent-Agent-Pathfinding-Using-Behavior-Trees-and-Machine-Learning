#include <bits/stdc++.h>
#include <vector>
#include <utility>
#include <boost/graph/adjacency_list.hpp>
#include <boost/property_map/property_map.hpp>
#include <boost/graph/graph_traits.hpp>
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/random.hpp>
#include <boost/random/mersenne_twister.hpp>
#include <boost/random/uniform_real_distribution.hpp>
#include <ctime>

using namespace std;
using namespace boost;

#define INF INT_MAX

// Define vertex properties for x and y coordinates
struct VertexProperties {
    double x, y;
};

// Define the graph type with vertex and edge properties
typedef adjacency_list<vecS, vecS, directedS, VertexProperties, property<edge_weight_t, double>> Graph;
typedef graph_traits<Graph>::vertex_descriptor Vertex;
typedef graph_traits<Graph>::edge_descriptor Edge;


// Define custom comparison function for pairs based on the second element
struct CompareSecond {
    bool operator()(const pair<int, double>& left, const pair<int, double>& right) const {
        return left.second > right.second; // Min heap based on the second element
    }
};

// Function to calculate Euclidean distance between two points
double euclideanDistance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

double manhattanDistance(double x1, double y1, double x2, double y2)
{
    return std::abs(x2 - x1) + std::abs(y2 - y1);
}


int getRandomVertex(int min, int max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> dis(min, max);
    return dis(gen);
}

// Function to generate an array of random integers
std::vector<int> generateRandomVector(int n, int min_val, int max_val, int seed) {
    std::vector<int> result;
    
    // Seed the random number generator using std::random_device
    // std::random_device rd;
    // std::mt19937 rng(rd());
    std::mt19937 rng(seed);
    
    // Define the distribution
    std::uniform_int_distribution<int> dist(min_val, max_val);
    
    // Generate random integers and fill the result vector
    for (int i = 0; i < n; ++i) {
        result.push_back(dist(rng));
    }
    
    return result;
}


long avgMaxFringeA = 0;
long avgMaxFillA = 0;
long avgMaxFringeD = 0;
long avgMaxFillD = 0;


// Function to perform A* algorithm
vector<double> astar(Graph& g, int sourceVertex, int targetVertex, int numVertices) {

    vector<bool> visited(numVertices, false);
    vector<double> dist(numVertices, numeric_limits<double>::infinity());
    vector<double> heuristic(numVertices);
    vector<int> parent(numVertices, -1);

    int maxFringe = 1;
    int maxFill = 0;

    // Calculate heuristic for each node (in this case, Euclidean distance to the target)
    for (int i = 0; i < numVertices; ++i) {
        heuristic[i] = euclideanDistance(g[i].x, g[i].y, g[targetVertex].x, g[targetVertex].y);
    }

    priority_queue<pair<int, double>, vector<pair<int, double>>, CompareSecond> pq; //fringe

    dist[sourceVertex] = 0;

    pq.push(make_pair(sourceVertex, (dist[sourceVertex] + heuristic[sourceVertex]) ));

    while (!pq.empty()) {
        int u = pq.top().first;
        int d = pq.top().second;
        pq.pop();
        maxFill++;

        if (u == targetVertex) // Target reached
            break;

        if (visited[u]) continue;
        visited[u] = true;

        Graph::out_edge_iterator ei, ei_end;
        for (tie(ei, ei_end) = out_edges(vertex(u, g), g); ei != ei_end; ++ei) {
            Vertex s = source(*ei, g);
            Vertex v = target(*ei, g);
            double weight = get(edge_weight_t(), g, *ei);

            if (!visited[v] && dist[u] != numeric_limits<double>::infinity() && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push(make_pair(v, (dist[v] + heuristic[v]) ) );
                parent[v] = u;
                maxFringe++;
            }
        }

    }

    // cout<<"parent chain : ";
    // int t = targetVertex;
    // while(true){
    //     cout<<t<<" <- ";
    //     int p = parent[t];
    //     t = p;
    //     if(t == -1){
    //         break;
    //     }
    // }

    // cout<<"\n";
    // cout<<"Max Fringe Size (Open List yet to be visited): "<<maxFringe<<"\n";
    // cout<<"Max Fill size (Closed List already visited and shortest distance found) : "<<maxFill<<"\n";

    avgMaxFillA += maxFill;
    avgMaxFringeA += maxFringe;

    return dist;
}



vector<double> dijkstra(Graph &g, int sourceVertex, int targetVertex, int numVertices) {

    vector<double> dist(numVertices, INF);
    vector<bool> visited(numVertices, false);
    vector<int> parent(numVertices, -1);

    parent[sourceVertex] = -1;

    // lenth of pq will determine the fringe
    priority_queue<pair<int, double>, vector<pair<int, double>>, CompareSecond> pq; //fringe

    dist[sourceVertex] = 0;
    pq.push(make_pair(sourceVertex, dist[sourceVertex]));

    int maxFringe = 1;
    int maxFill = 0;

    while (!pq.empty()) {

        int u = pq.top().first;
        int d = pq.top().second;
        pq.pop();
        maxFill++;
        

        if (u == targetVertex) // Stop early if the target is reached
            break;

        if (visited[u]) continue;
        visited[u] = true;

        // Get all out-edges of vertex u
        Graph::out_edge_iterator ei, ei_end;
        for (tie(ei, ei_end) = out_edges(vertex(u, g), g); ei != ei_end; ++ei) {
            Vertex sourceVertex = source(*ei, g);
            Vertex v = target(*ei, g);
            double weight = get(edge_weight_t(), g, *ei);

            //sourceVertex can be used as int
            // std::cout << "Edge from " << sourceVertex << " to " << v << std::endl;

            if (!visited[v] && dist[u] != INF && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push(make_pair(v, dist[v]));
                maxFringe++;
            }
        }

    }

    // cout<<"parent chain : ";
    // int t = targetVertex;
    // while(true){
    //     cout<<t<<" <- ";
    //     int p = parent[t];
    //     t = p;
    //     if(t == -1){
    //         break;
    //     }
    // }

    // cout<<"\n";
    // cout<<"Max Fringe Size (Open List yet to be visited): "<<maxFringe<<"\n";
    // cout<<"Max Fill size (Closed List already visited and shortest distance found) : "<<maxFill<<"\n";

    avgMaxFillD += maxFill;
    avgMaxFringeD += maxFringe;

    return dist;
}



int main() {

    const int number_of_vertices = 10000;

    boost::random::mt19937 rng;
    rng.seed(static_cast<unsigned int>(std::time(0)));

    // Define the range for random edge weights (positive only)
    // boost::random::uniform_real_distribution<double> dist_weight(0.1, 20.0);

    // Create a graph
    Graph g(number_of_vertices);

    // Generate random x and y coordinates for each vertex
    boost::random::uniform_real_distribution<double> distribution(0.0, 500.0); // Range of coordinates [0, 1000]
    boost::variate_generator<boost::mt19937&, boost::random::uniform_real_distribution<double>> rand_x(rng, distribution);
    boost::variate_generator<boost::mt19937&, boost::random::uniform_real_distribution<double>> rand_y(rng, distribution);

    // Assign x and y coordinates to each vertex
    for (int i = 0; i < number_of_vertices; ++i) {
        g[i].x = rand_x();
        g[i].y = rand_y();

        // if(i < 10){
        //     cout<<g[i].x<<" "<<g[i].y<<"\n";
        // }
    }

    // Generate random directed edges with positive weights
    for (int i = 0; i < number_of_vertices; i++) {
        for(int j = 0; j < number_of_vertices; j++){

            double x1 = g[i].x;
            double y1 = g[i].y;

            double x2 = g[j].x;
            double y2 = g[j].y;

            double manhattan_weight = manhattanDistance(x1, y1, x2, y2);

            add_edge(i, j, manhattan_weight, g);
        }
    }

    int numVertices = num_vertices(g);
    int numEdges = num_edges(g);
    std::cout << "Number of vertices: " << numVertices << std::endl;
    std::cout << "Number of edges: " << numEdges << "\n\n";

    int randomCount = 10;

    //create random vertice array where the range will be from 0 to num_vertices-1
    vector<int> uVector = generateRandomVector(randomCount, 0, numVertices-1, 785);
    vector<int> vVector = generateRandomVector(randomCount, 0, numVertices-1, 654);


    vector<double> dijkstraDist(randomCount, -1);
    vector<double> aStarDist(randomCount, -1);


    cout<<"\n\nCustom Djikstra : \n\n\n";

    double avgDjikstraTime = 0.f;

    for(int i = 0; i < randomCount; i++){
        
        int u = uVector[i];
        int v = vVector[i];

        auto start_time = std::chrono::steady_clock::now();

        vector<double> customdistancesD = dijkstra(g, u, v, numVertices);

        auto end_time = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        // std::cout << "Djikstra Algorithm Runtime: " << duration.count() << " microseconds\n";

        avgDjikstraTime += duration.count();
        dijkstraDist[i] = customdistancesD[i];
        // cout<<"Shortest distance weight sum : "<<customdistancesD[i]<<"\n\n";
    }

    cout<<"\n\n"<<"Avg Djikstra Time : "<<(avgDjikstraTime/randomCount)<<"\n\n";
    cout<<"\n\n"<<"Avg Max Fringe Dijkstra : "<<(avgMaxFringeD/randomCount)<<"\n\n";
    cout<<"\n\n"<<"Avg Max Fill Dijkstra : "<<(avgMaxFillD/randomCount)<<"\n\n";
    



    cout<<"Custom A* : \n\n\n";

    double avgAStarTime = 0.f;
    for(int i = 0; i < randomCount; i++){

        int u = uVector[i];
        int v = vVector[i];

        auto start_time = std::chrono::steady_clock::now();

        vector<double> customdistancesA = astar(g, u, v, numVertices);

        auto end_time = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        // std::cout << "A* Algorithm Runtime: " << duration.count() << " microseconds\n";

        avgAStarTime += duration.count();
        aStarDist[i] = customdistancesA[i];
        // cout<<"Shortest distance weight sum : "<<customdistancesA[i]<<"\n\n";
    }

    cout<<"\n\n"<<"Avg AStar Time : "<<(avgAStarTime/randomCount)<<"\n\n";
    cout<<"\n\n"<<"Avg Max Fringe A* : "<<(avgMaxFringeA/randomCount)<<"\n\n";
    cout<<"\n\n"<<"Avg Max Fill A* : "<<(avgMaxFillA/randomCount)<<"\n\n";

    long count = 0;

    for(int i = 0; i < randomCount; i++){
        if(aStarDist[i] != dijkstraDist[i]){
            count++;
        }
    }

    cout<<"\n\nTotal mismatch : "<<count<<"\n";


    return 0;
}
