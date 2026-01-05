#include <bits/stdc++.h>
#include <vector>
#include <utility>
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/dijkstra_shortest_paths.hpp>
#include <boost/property_map/property_map.hpp>
#include <boost/graph/graph_traits.hpp>
#include <cmath>

using namespace std;
using namespace boost;

#define INF INT_MAX

// Define custom comparison function for pairs based on the second element
struct CompareSecond {
    bool operator()(const pair<int, double>& left, const pair<int, double>& right) const {
        return left.second > right.second; // Min heap based on the second element
    }
};


// Define vertex properties for label
struct VertexProperties {
    std::string label;
    double x;
    double y;
};

// Define the graph type with vertex and edge properties
typedef adjacency_list<vecS, vecS, directedS, VertexProperties, property<edge_weight_t, double>> Graph;
typedef graph_traits<Graph>::vertex_descriptor Vertex;
typedef property_map<Graph, vertex_index_t>::type IndexMap;

//function to get random vertex
int getRandomVertex(){
    // Set seed for reproducibility
    // std::mt19937 rng(123); //seed
    std::mt19937 rng(std::time(nullptr));


    // Define the range for the random number
    std::uniform_int_distribution<int> distribution(0, 21);

    // Generate the random number
    int random_number = distribution(rng);

    return random_number;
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

// Function to calculate Euclidean distance between two points
double euclideanDistance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2)) * 1000;
}

int manhattanDistance(int x1, int y1, int x2, int y2) {
    return std::abs(x2 - x1) + std::abs(y2 - y1);
}

constexpr double kEarthRadiusKm = 6371.0;

double deg2rad(double deg) {
    return deg * (M_PI / 180.0);
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    double dlat = deg2rad(lat2 - lat1);
    double dlon = deg2rad(lon2 - lon1);

    double a = std::sin(dlat/2) * std::sin(dlat/2) +
               std::cos(deg2rad(lat1)) * std::cos(deg2rad(lat2)) *
               std::sin(dlon/2) * std::sin(dlon/2);
    double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1-a));
    double distance = kEarthRadiusKm * c * 1;  // Convert to meters
    return distance;
}


double getRandomDouble() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dis(0.f,1000.f);
    return dis(gen);
}


// Function to perform A* algorithm
vector<double> astar(Graph& g, int sourceVertex, int targetVertex, int numVertices, vector<double> heuristic) {

    // cout<<"\n"<<sourceVertex<<"("<<g[sourceVertex].label<<") ==> "<<targetVertex<<"("<<g[targetVertex].label<<")\n";


    vector<bool> visited(numVertices, false);
    vector<double> dist(numVertices, numeric_limits<double>::infinity());
    // vector<double> heuristic(numVertices);
    vector<int> parent(numVertices, -1);

    int maxFringe = 1;
    int maxFill = 0;

    // Calculate heuristic for each node (in this case, Euclidean distance to the target)
    // for (int i = 0; i < numVertices; ++i) {
    //     heuristic[i] = haversine(g[i].x, g[i].y, g[targetVertex].x, g[targetVertex].y);
    //     cout<<"heuristic["<<i<<"] : "<<heuristic[i]<<"\n";
    // }

    // cout<<"\n";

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

    // cout<<"\nparent chain : ";
    // int t = targetVertex;
    // while(true){
    //     cout<<t<<"("<<heuristic[t]<<") "<<" <- ";
    //     int p = parent[t];
    //     t = p;
    //     if(t == -1){
    //         break;
    //     }
    // }

    

    // cout<<"\n";
    // cout<<"Max Fringe Size (Open List yet to be visited): "<<maxFringe<<"\n";
    // cout<<"Max Fill size (Closed List already visited and shortest distance found) : "<<maxFill<<"\n";

    return dist;

}



vector<double> dijkstra(Graph &g, int sourceVertex, int targetVertex, int numVertices) {

    // cout<<"\n"<<sourceVertex<<"("<<g[sourceVertex].label<<") ==> "<<targetVertex<<"("<<g[targetVertex].label<<")\n";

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

    // cout<<"\nparent chain : ";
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

    return dist;
}



int main() {
    Graph g;

    // Add vertices with labels
    Vertex v0 = add_vertex(VertexProperties{"TalleyUnion", 35.7833924,	-78.6706932}, g);
    Vertex v1 = add_vertex(VertexProperties{"JordanHall", 35.7817755,	-78.6762602}, g);
    Vertex v2 = add_vertex(VertexProperties{"MillerField", 35.7826776,	-78.6743637}, g);
    Vertex v3 = add_vertex(VertexProperties{"Gym", 35.7826388,	-78.6715491}, g);
    Vertex v4 = add_vertex(VertexProperties{"HillLibrary", 35.7877327,	-78.6706277}, g);
    Vertex v5 = add_vertex(VertexProperties{"EB1", 35.771565,	-78.6751081}, g);
    Vertex v6 = add_vertex(VertexProperties{"EB2", 35.7719356	,-78.674002}, g);
    Vertex v7 = add_vertex(VertexProperties{"EB3", 35.7709745,	-78.6737078}, g);
    Vertex v8 = add_vertex(VertexProperties{"Oval", 35.7708033	,-78.6749164}, g);
    Vertex v9 = add_vertex(VertexProperties{"HuntLibrary", 35.7692668,	-78.6766147}, g);
    Vertex v10 = add_vertex(VertexProperties{"VarsityLot", 35.7795555,	-78.6852347}, g);
    Vertex v11 = add_vertex(VertexProperties{"GreekVillage",35.7805498	,-78.6815992}, g);
    Vertex v12 = add_vertex(VertexProperties{"GasStation", 35.781646,	-78.6787959}, g);
    Vertex v13 = add_vertex(VertexProperties{"PizzaShop",35.7801992	,-78.675303}, g);
    Vertex v14 = add_vertex(VertexProperties{"Starbucks", 35.7840086	,-78.6711142}, g);
    Vertex v15 = add_vertex(VertexProperties{"Textile", 35.7704285,	-78.6787316}, g);
    Vertex v16 = add_vertex(VertexProperties{"CaseDining", 35.7828286,	-78.6695787}, g);
    Vertex v17 = add_vertex(VertexProperties{"ESKingHousing", 35.7875137	,-78.6885757}, g);
    Vertex v18 = add_vertex(VertexProperties{"WesternBlvd", 35.7850212	,-78.6872169}, g);
    Vertex v19 = add_vertex(VertexProperties{"BaseballGround", 35.7827261	,-78.6707038}, g);
    Vertex v20 = add_vertex(VertexProperties{"LakeRaleigh", 35.7653527,	-78.6818877}, g);
    Vertex v21 = add_vertex(VertexProperties{"Witherspoon", 35.785097,	-78.6745151}, g);

    // Add weighted edges

    add_edge(v0, v3, 1.0f, g);
    add_edge(v0, v4, 4.8f, g);
    add_edge(v0, v6, 12.5f, g);
    add_edge(v0, v14, 0.8f, g); 
    add_edge(v0, v19, 0.75, g);

    add_edge(v1, v12, 2.3f, g);
    add_edge(v1, v13, 1.95f, g);
    add_edge(v1, v21, 4.0f, g);
    add_edge(v1, v3, 4.1f, g);

    add_edge(v2, v1, 1.3f, g);
    add_edge(v2, v3, 2.9f, g);
    add_edge(v2, v19, 3.9f, g);
    add_edge(v2, v21, 3.15f, g);
    
    add_edge(v3, v1, 4.1f, g);
    add_edge(v3, v2, 2.9f, g);
    add_edge(v3, v19, 0.9f, g);

    add_edge(v4, v0, 4.8f, g);
    add_edge(v4, v16, 5.8f, g);

    add_edge(v5, v8, 1.1f, g);
    add_edge(v5, v15, 3.5f, g);
    add_edge(v5, v6, 1.08f, g);

    add_edge(v6, v0, 12.5f, g);
    add_edge(v6, v8, 1.6f, g);
    add_edge(v6, v5, 1.08f, g);
    add_edge(v6, v7, 1.1f, g);

    add_edge(v7, v8, 1.1f, g); 
    add_edge(v7, v6, 1.1f, g);

    add_edge(v8, v5, 1.1f, g);
    add_edge(v8, v7, 1.1f, g);
    add_edge(v8, v6, 1.6f, g);
    add_edge(v8, v9, 2.3f, g);
   
    add_edge(v9, v15, 2.3f, g);
    add_edge(v9, v20, 6.5f, g);
    add_edge(v9, v8, 2.3f, g);

    add_edge(v10, v18, 6.3f, g);
    add_edge(v10, v11, 3.4f, g);

    add_edge(v11, v10, 3.4f, g);
    add_edge(v11, v12, 2.8f, g);
    add_edge(v11, v13, 5.7f, g);

    add_edge(v12, v11, 2.8f, g);
    add_edge(v12, v1, 2.3f, g);
    add_edge(v12, v13, 3.5f, g);
    add_edge(v12, v18, 8.3f, g);

    add_edge(v13, v12, 3.5f, g);
    add_edge(v13, v1, 1.95f, g);
    add_edge(v13, v11, 5.7f, g);

    add_edge(v14, v0, 0.8f, g);

    add_edge(v15, v9, 2.3f, g);
    add_edge(v15, v5, 3.5f, g);
    add_edge(v15, v20, 6.4f, g);

    add_edge(v16, v19, 1.1f, g);
    add_edge(v16, v4, 5.8f, g);

    add_edge(v17, v18, 3.0f, g);
    add_edge(v17, v21, 12.9f, g);

    add_edge(v18, v17, 3.0f, g);
    add_edge(v18, v10, 6.3f, g);
    add_edge(v18, v21, 11.3f, g);
    add_edge(v18, v12, 8.3f, g);

    add_edge(v19, v16, 1.1f, g);
    add_edge(v19, v0, 0.75f, g);
    add_edge(v19, v3, 0.9f, g);
    add_edge(v19, v2, 3.9f, g);

    add_edge(v20, v9, 6.5f, g);
    add_edge(v20, v15, 6.4f, g);

    add_edge(v21, v1, 4.0f, g);
    add_edge(v21, v17, 12.9f, g);
    add_edge(v21, v18, 11.3f, g);
    add_edge(v21, v2, 3.15f, g);

    int numVertices = num_vertices(g);
    int numEdges = num_edges(g);

    cout << "Number of vertices: " << numVertices << "\n";
    cout << "Number of edges: " << numEdges << "\n\n";

    int randomCount = 1000;

    vector<int> uVector = generateRandomVector(randomCount, 0, 21, 785);
    vector<int> vVector = generateRandomVector(randomCount, 0, 21, 654);


    vector<double> DTruth(randomCount);
    vector<double> ATruth(randomCount);


    // cout<<"\n Djikstra on vertex 0 to all other vertices: \n\n\n";

    // double avgDjikstraTime = 0.f;

    // for(int i = 0; i < numVertices; i++){
    //     auto start_time = std::chrono::steady_clock::now();

    //     vector<double> customdistancesD = dijkstra(g, 0, i, numVertices);

    //     auto end_time = std::chrono::steady_clock::now();
    //     auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
    //     // std::cout << "Djikstra Algorithm Runtime: " << duration.count() << " microseconds\n";

    //     avgDjikstraTime += duration.count();

    //     // cout<<"Shortest distance weight sum : "<<customdistancesD[i]<<"\n\n";
    // }

    // cout<<"\n\n"<<"Avg Djikstra Time : "<<(avgDjikstraTime/numVertices)<<"\n\n\n";


    cout<<"\n Running Djikstra "<< randomCount <<" times for random vertices: \n\n";

    double avgDjikstraTimeRandom = 0.f;

    for(int i = 0; i < randomCount; i++){
        // cout<<i<<"\n";
        auto start_time = std::chrono::steady_clock::now();

        int u = uVector[i];
        int v = vVector[i];
        vector<double> customdistancesD = dijkstra(g, u, v, numVertices);

        auto end_time = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        // std::cout << "Djikstra Algorithm on Random Runtime: " << duration.count() << " microseconds\n";

        avgDjikstraTimeRandom += duration.count();

        // cout<<"Shortest distance weight sum from "<<u<<" to "<<v<<" : "<<customdistancesD[v]<<"\n\n";
        DTruth[i] =  customdistancesD[v];
    }

    cout<<"\n"<<"Avg Djikstra Random Time : "<<(avgDjikstraTimeRandom/randomCount);

    
    cout<<"\n\n";


    vector<double> heuristic(numVertices);
    vector<double> customdistancesA;
    double avgAStarTime = 0.f;


    // cout<<"Runnign A* on vertex 0 to all vertices : \n\n\n";

    
    // for(int i = 0; i < numVertices; i++){

    //     // Calculate heuristic for each node (in this case, Euclidean distance to the target)
    //     for (int j = 0; j < numVertices; j++) {
    //         heuristic[j] = haversine(g[j].x, g[j].y, g[i].x, g[i].y);
    //         // cout<<"heuristic["<<i<<"] : "<<heuristic[i]<<"\n";
    //     }

    //     auto start_time = std::chrono::steady_clock::now();

    //     vector<double> customdistancesA = astar(g, 0, i, numVertices, heuristic);

    //     auto end_time = std::chrono::steady_clock::now();
    //     auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);

    //     // std::cout << "A* Algorithm Runtime: " << duration.count() << " microseconds\n";

    //     avgAStarTime += duration.count();

    //     // cout<<"Shortest distance weight sum : "<<customdistancesA[i]<<"\n\n";
    // }

    // cout<<"\n\n"<<"Avg AStar Time : "<<(avgAStarTime/numVertices)<<"\n\n\n";

    
    cout<<"\n\nRunning A* "<< randomCount <<" times on random vertices : \n\n\n";

    double avgAStarTimeRandom = 0.f;
    
    for(int i = 0; i < randomCount; i++){
        // cout<<i<<"\n";

        int u = uVector[i];
        int v = vVector[i];

        // Calculate heuristic for each node (in this case, Euclidean distance to the target)
        for (int j = 0; j < numVertices; j++) {
            // heuristic[j] = getRandomDouble(); //randomHeuristic(g[j].x, g[j].y, g[v].x, g[v].y);
            heuristic[j] = haversine(g[j].x, g[j].y, g[v].x, g[v].y);

            // cout<<"heuristic["<<i<<"] : "<<heuristic[i]<<"\n";
        }

        auto start_time = std::chrono::steady_clock::now();
        
        customdistancesA = astar(g, u, v, numVertices, heuristic);

        auto end_time = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        // std::cout << "A* Algorithm Random Runtime: " << duration.count() << " microseconds\n";

        avgAStarTimeRandom += duration.count();

        // cout<<"Shortest distance weight sum from "<<u<<" to "<<v<<" : "<<customdistancesA[v]<<"\n\n";
        ATruth[i] = customdistancesA[v];
    }

    cout<<"\n\n"<<"Avg AStar Time on Random vertices : "<<(avgAStarTimeRandom/randomCount)<<"\n\n";


    cout<<"Errors : \n\n";
    int count = 0;
    for(int i = 0; i < randomCount; i++){
        if(DTruth[i] != ATruth[i]){
            // cout<<i<<"\n";
            count ++;
        }
    }
    cout<<count<<"\n";


    return 0;
}
