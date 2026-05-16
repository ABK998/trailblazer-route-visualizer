#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <cmath>
#include <vector>
#include <random>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <set>
#include <algorithm>
#include <iostream>
#include "Graph.h" // for Dijkstra/Shortest Path logic

// City Data
struct CityData {
    std::string name;
    int population;
    std::string district;
    float latitude;
    float longitude;
    std::vector<std::string> closestCities;
    std::vector<float> distances;
};

// Styling
void SetupImGuiStyle() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 8.0f;
    style.FrameRounding = 5.0f;
    style.PopupRounding = 5.0f;
    style.ScrollbarRounding = 12.0f;
    style.GrabRounding = 12.0f;
    style.FrameBorderSize = 0.0f;
    style.WindowBorderSize = 0.0f;

    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg] = ImVec4(0.08f, 0.08f, 0.10f, 1.00f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.12f, 0.12f, 0.15f, 0.90f);
    colors[ImGuiCol_Border] = ImVec4(0.2f, 0.2f, 0.2f, 0.50f);
    colors[ImGuiCol_Button] = ImVec4(0.20f, 0.25f, 0.30f, 1.00f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.06f, 0.53f, 0.98f, 1.00f);
    colors[ImGuiCol_Text] = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
}

class GraphVisualizer {
private:
    Graph* myGraph;
    int numNodes;
    int selectedNode;
    float nodeRadius;
    bool is_generated;

    std::vector<float> nodeX;
    std::vector<float> nodeY;
    std::vector<std::pair<int, int>> edges;
    std::vector<int> weights;
    std::vector<int> shortest_path;
    std::vector<int> stak;

    std::vector<CityData> cities;
    std::map<std::string, int> cityNameToIndex;

    // Large coordinate map
    std::map<std::string, std::pair<float, float>> cityCoordinates = {
        {"Lahore", {31.5820, 74.3294}}, {"Faisalabad", {31.4187, 73.0791}}, {"Rawalpindi", {33.6261, 73.0714}},
        {"Gujranwala", {32.1664, 74.1959}}, {"Multan", {30.1815, 71.4922}}, {"Sargodha", {32.0825, 72.6691}},
        {"Sialkot", {32.4945, 74.5229}}, {"Bahawalpur", {29.3957, 71.6833}}, {"Jhang", {31.2681, 72.3181}},
        {"Sheikhupura", {31.7130, 73.9850}}, {"Gujrat", {32.5711, 74.0750}}, {"Sahiwal", {30.6704, 73.1067}},
        {"Okara", {30.8081, 73.4596}}, {"Rahim Yar Khan", {28.4202, 70.2952}}, {"Dera Ghazi Khan", {30.0561, 70.6403}},
        {"Kasur", {31.1177, 74.4507}}, {"Wah Cantonment", {33.7715, 72.7511}}, {"Burewala", {30.1667, 72.6500}},
        {"Hafizabad", {32.0708, 73.6881}}, {"Chiniot", {31.7209, 72.9783}}, {"Jhelum", {32.9425, 73.7257}},
        {"Kamoke", {31.9765, 74.2220}}, {"Khanewal", {30.3017, 71.9321}}, {"Sadiqabad", {28.3089, 70.1261}},
        {"Muridke", {31.8003, 74.2556}}, {"Bahawalnagar", {29.9976, 73.2521}}, {"Muzaffargarh", {30.0703, 71.1934}},
        {"Mandi Bahauddin", {32.5872, 73.4917}}, {"Daska", {32.3267, 74.3500}}, {"Pakpattan", {30.3481, 73.3897}},
        {"Chakwal", {32.9328, 72.8630}}, {"Gojra", {31.1494, 72.6833}}, {"Vehari", {30.0452, 72.3489}},
        {"Ahmadpur East", {29.1436, 71.2572}}, {"Chishtian", {29.7960, 72.8573}}, {"Samundri", {31.0611, 72.9500}},
        {"Attock", {33.7667, 72.3667}}, {"Jaranwala", {31.3333, 73.4189}}, {"Hasilpur", {29.7000, 72.5500}},
        {"Kamalia", {30.7278, 72.6472}}, {"Gujranwala Cantonment", {32.1500, 74.1833}}, {"Arifwala", {30.2917, 73.0683}},
        {"Kot Abdul Malik", {31.8667, 73.9833}}, {"Jatoi", {29.5333, 70.9167}}, {"Jampur", {29.6431, 70.5969}},
        {"Wazirabad", {32.4428, 74.0694}}, {"Layyah", {30.9612, 70.9428}}, {"Shujabad", {29.8806, 71.2958}},
        {"Haroonabad", {29.6114, 73.1378}}, {"Jalalpur Jattan", {32.6417, 74.2058}}, {"Lodhran", {29.5339, 71.6322}},
        {"Kot Addu", {30.4689, 70.9647}}, {"Mian Channu", {30.4417, 72.3511}}, {"Khushab", {32.2981, 72.3528}},
        {"Rajanpur", {29.1043, 70.3297}}, {"Taxila", {33.7469, 72.8397}}, {"Bhakkar", {31.6260, 71.0656}},
        {"Narowal", {32.1017, 74.8728}}, {"Mianwali", {32.5853, 71.5436}}, {"Shakargarh", {32.2639, 75.1581}},
        {"Mailsi", {29.8014, 72.1761}}, {"Alipur", {29.3797, 70.9106}}, {"Toba Tek Singh", {30.9714, 72.4828}},
        {"Dipalpur", {30.6681, 73.6503}}, {"Haveli Lakha", {30.4650, 73.6881}}, {"Lala Musa", {32.7019, 73.9564}},
        {"Pattoki", {31.0200, 73.8531}}, {"Taunsa", {30.7044, 70.6550}}, {"Pasrur", {32.2628, 74.6656}},
        {"Gujar Khan", {33.2542, 73.3042}}, {"Sangla Hill", {31.7022, 73.4733}}, {"Kharian", {32.8144, 73.8711}},
        {"Kot Radha Kishan", {31.1689, 74.0950}}, {"Renala Khurd", {30.8747, 73.5981}}, {"Ludhewala Waraich", {32.1500, 74.1500}},
        {"Sarai Alamgir", {32.9050, 73.7583}}, {"Hujra Shah Muqeem", {30.7419, 73.8244}}, {"Lalian", {31.8258, 72.8006}},
        {"Kahror Pacca", {29.6267, 71.9139}}, {"Nankana Sahib", {31.4500, 73.7000}}, {"Kunjah", {32.5333, 73.9833}},
        {"Jalal Pur Pirwala", {29.5047, 71.2156}}, {"Firozwala", {31.8833, 74.0667}}, {"Allahabad", {29.4650, 71.7372}},
        {"Dinga", {32.6400, 73.7197}}, {"Shahkot", {31.5667, 73.4833}}, {"Fazilpur", {29.7167, 71.4833}},
        {"Dijkot", {31.2606, 72.9258}}, {"Fort Abbas", {29.1939, 72.8647}}, {"Fatehjang", {33.5658, 72.4583}},
        {"Farooqabad", {31.2944, 73.1158}}, {"Chunian", {30.9694, 73.9778}}, {"Chichawatni", {30.5294, 72.6906}},
        {"Kabirwala", {30.4047, 71.8653}}, {"Phool Nagar", {31.2333, 74.0333}}, {"Sambrial", {32.4783, 74.3528}},
        {"Jauharabad", {32.2917, 72.2875}}, {"Pir Mahal", {30.7667, 72.4333}}, {"Dina", {32.9758, 73.5383}},
        {"Pindi Bhattian", {31.8997, 73.2706}}, {"Khurianwala", {31.5033, 73.2744}}, {"Chak Jhumra", {31.5644, 73.1972}},
        {"Talagang", {32.9281, 72.4156}}, {"Tandlianwala", {31.0322, 73.1319}}, {"Bhalwal", {32.2642, 72.8978}},
        {"Nowshera Virkan", {31.9933, 73.9658}}, {"Kot Momin", {32.1833, 72.5833}}, {"Ghakhar", {32.2828, 74.1181}},
        {"Pindi Gheb", {33.2500, 72.2667}}, {"Daud Khel", {32.8764, 71.5761}}, {"Kallar Syedan", {33.5064, 73.6508}},
        {"Kahuta", {33.5919, 73.3869}}, {"Rawal Town", {33.5651, 73.0169}}, {"Hassan Abdal", {33.8197, 72.6889}},
        {"Mustafabad", {31.2231, 73.9928}}, {"Qila Didar Singh", {32.0972, 74.0183}}, {"Phalia", {32.4308, 73.5817}},
        {"Harappa", {30.6283, 72.8636}}, {"Chenab Nagar", {31.2667, 72.9833}}, {"Rahimyar Khan", {28.4204, 70.2995}},
        {"Bahawal Nagar", {29.9987, 73.2572}}
    };

    ImVec2 panOffset;
    float zoomLevel;
    bool isPanning;
    ImVec2 lastMousePos;

public:
    GraphVisualizer() {
        nodeRadius = 25.0f;

        selectedNode = -1;
        is_generated = false;
        panOffset = ImVec2(0, 0);
        zoomLevel = 0.3f;
        isPanning = false;

        LoadCitiesData();
        numNodes = cities.size();
        myGraph = new Graph(numNodes);

        GenerateLayoutFromCoordinates();
        GenerateEdges();
    }

    ~GraphVisualizer() {
        delete myGraph;
    }

    bool LoadCitiesData() {
        std::ifstream file("punjab_cities_distances.csv");
        if (!file.is_open()) {
            std::cerr << "Error: Could not open punjab_cities_distances.csv" << std::endl;
            return false;
        }
        std::string line;
        std::getline(file, line); // Skip header

        int index = 0;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            CityData city;
            std::getline(ss, city.name, ',');

            for (int i = 0; i < 5; i++) {
                std::string closestCity, distanceStr;
                std::getline(ss, closestCity, ',');
                std::getline(ss, distanceStr, ',');
                if (!closestCity.empty() && !distanceStr.empty()) {
                    city.closestCities.push_back(closestCity);
                    city.distances.push_back(std::stof(distanceStr));
                }
            }

            auto coordIt = cityCoordinates.find(city.name);
            if (coordIt != cityCoordinates.end()) {
                city.latitude = coordIt->second.first;
                city.longitude = coordIt->second.second;
            } else {
                city.latitude = 31.5; city.longitude = 73.0;
            }

            cityNameToIndex[city.name] = index++;
            cities.push_back(city);
        }
        file.close();
        return true;
    }

    // Layout
    void GenerateLayoutFromCoordinates() {
        nodeX.clear();
        nodeY.clear();

        float minLat = 100, maxLat = -100;
        float minLon = 200, maxLon = -200;

        for (const auto& city : cities) {
            minLat = std::min(minLat, city.latitude);
            maxLat = std::max(maxLat, city.latitude);
            minLon = std::min(minLon, city.longitude);
            maxLon = std::max(maxLon, city.longitude);
        }

        const float canvasWidth = 6000.0f;
        const float canvasHeight = 5000.0f;
        const float padding = 300.0f;

        for (const auto& city : cities) {
            float normalizedX = (city.longitude - minLon) / (maxLon - minLon);
            float x = padding + normalizedX * (canvasWidth - 2 * padding);
            float normalizedY = (city.latitude - minLat) / (maxLat - minLat);
            float y = canvasHeight - padding - normalizedY * (canvasHeight - 2 * padding);
            nodeX.push_back(x);
            nodeY.push_back(y);
        }

        // Simple Nudge
        for(int i=0; i<numNodes; i++) {
            for(int j=i+1; j<numNodes; j++) {
                float dx = nodeX[i] - nodeX[j];
                float dy = nodeY[i] - nodeY[j];
                float dist = sqrt(dx*dx + dy*dy);
                if(dist < 50.0f) {
                    nodeX[j] += 40.0f;
                    nodeY[j] += 40.0f;
                }
            }
        }
    }

    void GenerateEdges() {
        edges.clear(); weights.clear();
        for (int i = 0; i < cities.size(); i++) {
            const CityData& city = cities[i];
            for (int j = 0; j < city.closestCities.size(); j++) {
                auto it = cityNameToIndex.find(city.closestCities[j]);
                if (it != cityNameToIndex.end()) {
                    int targetIndex = it->second;
                    if (i < targetIndex) {
                        edges.push_back({i, targetIndex});
                        weights.push_back(static_cast<int>(city.distances[j]));
                    }
                }
            }
        }
    }

    // drawing
    void DrawGraph() {
        ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);

        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.05f, 0.05f, 0.07f, 1.0f));
        ImGui::Begin("Punjab Cities Graph", nullptr,
            ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus);

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImVec2 canvas_pos = ImGui::GetCursorScreenPos();
        ImVec2 canvas_size = ImGui::GetContentRegionAvail();

        // event handling
        ImVec2 mouse_pos = ImGui::GetMousePos();
        if (ImGui::IsMouseClicked(1) && ImGui::IsWindowHovered()) {
            isPanning = true;
            lastMousePos = mouse_pos;
        }
        if (ImGui::IsMouseReleased(1)) isPanning = false;

        if (isPanning) {
            panOffset.x += (mouse_pos.x - lastMousePos.x);
            panOffset.y += (mouse_pos.y - lastMousePos.y);
            lastMousePos = mouse_pos;
        }

        if (ImGui::IsWindowHovered()) {
            float wheel = ImGui::GetIO().MouseWheel;
            if (wheel != 0.0f) {
                float oldZoom = zoomLevel;
                zoomLevel += wheel * 0.1f;
                zoomLevel = std::max(0.05f, std::min(zoomLevel, 5.0f));
                ImVec2 mouseCanvas(mouse_pos.x - canvas_pos.x, mouse_pos.y - canvas_pos.y);
                panOffset.x -= (mouseCanvas.x - panOffset.x) * (zoomLevel - oldZoom) / oldZoom;
                panOffset.y -= (mouseCanvas.y - panOffset.y) * (zoomLevel - oldZoom) / oldZoom;
            }
        }

        ImVec2 offset(canvas_pos.x + panOffset.x, canvas_pos.y + panOffset.y);

        const ImU32 COL_BG_GRID     = IM_COL32(255, 255, 255, 15);

        const ImU32 COL_EDGE_BASE   = IM_COL32(0, 200, 255, 90);

        const ImU32 COL_EDGE_HOVER  = IM_COL32(50, 255, 213, 200);
        const ImU32 COL_EDGE_PATH   = IM_COL32(255, 140, 0, 255);
        const ImU32 COL_NODE_BASE   = IM_COL32(0, 90, 180, 255);
        const ImU32 COL_NODE_GLOW   = IM_COL32(0, 150, 255, 80);
        const ImU32 COL_NODE_SELECT = IM_COL32(255, 200, 0, 255);
        const ImU32 COL_TEXT_SHADOW = IM_COL32(0, 0, 0, 255);
        const ImU32 COL_TEXT        = IM_COL32(230, 230, 230, 255);

        float GRID_STEP = 100.0f * zoomLevel;
        if (GRID_STEP < 20.0f) GRID_STEP = 20.0f;

        for (float x = fmodf(panOffset.x, GRID_STEP); x < canvas_size.x; x += GRID_STEP)
            draw_list->AddLine(ImVec2(canvas_pos.x + x, canvas_pos.y), ImVec2(canvas_pos.x + x, canvas_pos.y + canvas_size.y), COL_BG_GRID);
        for (float y = fmodf(panOffset.y, GRID_STEP); y < canvas_size.y; y += GRID_STEP)
            draw_list->AddLine(ImVec2(canvas_pos.x, canvas_pos.y + y), ImVec2(canvas_pos.x + canvas_size.x, canvas_pos.y + y), COL_BG_GRID);

        int hoveredNodeIndex = -1;
        float hitRadius = (nodeRadius * zoomLevel);
        if (hitRadius < 5.0f) hitRadius = 5.0f;

        for (int i = 0; i < numNodes; i++) {
            ImVec2 center(offset.x + nodeX[i] * zoomLevel, offset.y + nodeY[i] * zoomLevel);
            float dist = sqrtf(pow(mouse_pos.x - center.x, 2) + pow(mouse_pos.y - center.y, 2));
            if (dist <= hitRadius) {
                hoveredNodeIndex = i;
                break;
            }
        }

        if (hoveredNodeIndex != -1 && ImGui::IsMouseClicked(0)) {
            if (selectedNode == -1) {
                selectedNode = hoveredNodeIndex;
                stak.push_back(hoveredNodeIndex);
            } else {
                stak.push_back(hoveredNodeIndex);
                if (stak.size() == 2 && is_generated) {
                    shortest_path = myGraph->getShortestPath(stak[0], stak[1]);
                    stak.clear();
                    selectedNode = -1;
                } else if (!is_generated) {
                   stak.clear();
                   selectedNode = hoveredNodeIndex;
                   stak.push_back(selectedNode);
                }
            }
        }

        // edges
        for (size_t i = 0; i < edges.size(); i++) {
            int u = edges[i].first;
            int v = edges[i].second;

            ImVec2 p1(offset.x + nodeX[u] * zoomLevel, offset.y + nodeY[u] * zoomLevel);
            ImVec2 p2(offset.x + nodeX[v] * zoomLevel, offset.y + nodeY[v] * zoomLevel);

            if ((p1.x < 0 && p2.x < 0) || (p1.x > canvas_size.x && p2.x > canvas_size.x) ||
                (p1.y < 0 && p2.y < 0) || (p1.y > canvas_size.y && p2.y > canvas_size.y))
                continue;

            bool isPath = false;
            if (shortest_path.size() >= 2) {
                for(size_t j = 0; j < shortest_path.size() - 1; ++j){
                    int pathU = shortest_path[j];
                    int pathV = shortest_path[j+1];
                    if((u == pathU && v == pathV) || (v == pathU && u == pathV)){
                        isPath = true; break;
                    }
                }
            }

            bool isConnectedToHover = (hoveredNodeIndex == u || hoveredNodeIndex == v);

            ImU32 color = COL_EDGE_BASE;

            float thickness = 2.0f * zoomLevel;
            if(thickness < 1.0f) thickness = 1.0f;

            if (isPath) {
                color = COL_EDGE_PATH;
                thickness = 4.0f * zoomLevel;
                if(thickness < 2.0f) thickness = 2.0f;
            } else if (isConnectedToHover) {
                color = COL_EDGE_HOVER;
                thickness = 2.5f * zoomLevel;
            }

            draw_list->AddLine(p1, p2, color, thickness);

            if (isPath) {
                ImVec2 mid((p1.x + p2.x)/2, (p1.y + p2.y)/2);
                char wBuff[16]; snprintf(wBuff, sizeof(wBuff), "%d km", weights[i]);

                ImVec2 textSize = ImGui::CalcTextSize(wBuff);
                ImVec2 padding(3, 1);
                draw_list->AddRectFilled(
                    ImVec2(mid.x - textSize.x/2 - padding.x, mid.y - textSize.y/2 - padding.y),
                    ImVec2(mid.x + textSize.x/2 + padding.x, mid.y + textSize.y/2 + padding.y),
                    IM_COL32(0,0,0,220), 4.0f);
                draw_list->AddText(ImVec2(mid.x - textSize.x/2, mid.y - textSize.y/2), IM_COL32(255,255,255,255), wBuff);
            }
        }

        // nodes
        for (int i = 0; i < numNodes; i++) {
            ImVec2 center(offset.x + nodeX[i] * zoomLevel, offset.y + nodeY[i] * zoomLevel);

            if (center.x < -50 || center.x > canvas_size.x + 50 || center.y < -50 || center.y > canvas_size.y + 50)
                continue;

            float baseR = nodeRadius * zoomLevel;
            if (baseR < 3.0f) baseR = 3.0f;

            bool isHovered = (i == hoveredNodeIndex);
            bool isSelected = (i == selectedNode);
            bool inPath = (std::find(shortest_path.begin(), shortest_path.end(), i) != shortest_path.end());

            if (isHovered || isSelected || inPath) {
                draw_list->AddCircleFilled(center, baseR * 1.8f, COL_NODE_GLOW);
            }

            ImU32 bodyCol = COL_NODE_BASE;
            if (inPath) bodyCol = IM_COL32(255, 100, 50, 255);
            else if (isSelected) bodyCol = COL_NODE_SELECT;
            else if (isHovered) bodyCol = IM_COL32(0, 180, 255, 255);

            draw_list->AddCircleFilled(center, baseR, bodyCol);
            draw_list->AddCircle(center, baseR, IM_COL32(255, 255, 255, 180), 0, 1.5f);

            ImVec2 txtPos = ImVec2(center.x + baseR + 4, center.y - 7);
            draw_list->AddText(ImVec2(txtPos.x + 1, txtPos.y + 1), COL_TEXT_SHADOW, cities[i].name.c_str());
            draw_list->AddText(txtPos, COL_TEXT, cities[i].name.c_str());
        }

        // ui
        ImGui::SetCursorPos(ImVec2(20, 20));
        ImGui::BeginChild("Controls", ImVec2(350, 160), true, ImGuiWindowFlags_None);

        ImGui::TextColored(ImVec4(0.0f, 0.8f, 1.0f, 1.0f), "TrailBlazer Navigation");
        ImGui::Separator();

        if (is_generated == false) {
            if (!is_generated) {
                for (int i = 0; i < edges.size(); i++) {
                    myGraph->addEdge(edges[i].first, edges[i].second, weights[i]);
                }
                is_generated = true;
                std::cout << "Graph Generated." << std::endl;
            }
        }

        if (ImGui::CollapsingHeader("How to Use", ImGuiTreeNodeFlags_DefaultOpen))
        {
            ImGui::Indent();
            ImGui::TextWrapped("1. Click a city to be the Source.");
            ImGui::TextWrapped("2. Click another city to be the Destination.");
            ImGui::TextWrapped("3. The Travel Path is Highlighted.");
            ImGui::Unindent();
        }

        ImGui::Text("Selected: %s", (selectedNode >= 0) ? cities[selectedNode].name.c_str() : "None");
        ImGui::EndChild();

        ImGui::End();
        ImGui::PopStyleColor();
    }
};

int main() {
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(1920, 1080, "TrailBlazer", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();

    SetupImGuiStyle();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    GraphVisualizer visualizer;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        visualizer.DrawGraph();

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.05f, 0.05f, 0.07f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
