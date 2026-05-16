# TrailBlazer 🗺️

TrailBlazer is a modern desktop-based graph visualization and route simulation application built in **C++** using **Dear ImGui**, **GLFW**, and **OpenGL3**.  
The system visualizes interconnected Punjab cities as an interactive graph network and computes the shortest route between selected locations using a custom implementation of **Dijkstra’s Algorithm**.

---

# 🚀 Features

## 🌍 Interactive Punjab Map Visualization
- Displays Punjab cities as dynamically rendered graph nodes
- Real-time edge rendering between connected cities
- Geographic-style node placement system
- Smooth zooming and panning controls

## 🧠 Custom Dijkstra Pathfinding Engine
- Computes shortest paths between cities
- Dynamic route highlighting
- Distance-aware weighted graph traversal
- Fully custom backend implementation

## 🎮 Real-Time Interaction
- Left-click nodes to select cities
- Automatic shortest path generation
- Right-click drag for map navigation
- Mouse-wheel zoom support

## 🎨 Modern ImGui Interface
- Professional dark-themed UI
- Smooth rendering pipeline
- Real-time visualization updates
- Lightweight high-performance architecture

---

# 🛠️ Technologies Used

| Technology | Purpose |
|------------|----------|
| C++11 / C++14 | Core programming language |
| Dear ImGui | GUI rendering |
| GLFW3 | Window/context management |
| OpenGL3 | Graphics rendering |
| Custom Graph Structures | Pathfinding backend |
| Dijkstra Algorithm | Shortest path computation |

---

# 📂 Project Structure

```text
TrailBlazer/
│
├── main.cpp
├── Graph.cpp
├── Graph.h
├── MinHeap.cpp
├── MinHeap.h
├── List.cpp
├── List.h
├── punjab_cities_distances.csv
│
└── README.md
```

---

# 🖼️ Application Preview

## Main Visualization Window

![TrailBlazer Preview](images/1.png)

---

# ⚙️ Setup Instructions

## 1️⃣ Install Requirements

Ensure the following are installed:

- Code::Blocks (MinGW version recommended)
- GLFW3
- OpenGL
- Dear ImGui
- C++ Compiler (GCC / MinGW-w64)

---

# 🔧 GLFW Setup

Get All Required Libraries from Libs folder inside Repo:

- Extract GLFW to:

```text
C:\glfw
```

---

# 📌 Configure Include Directories

Go to:

```text
Project → Build Options → Search Directories → Compiler
```

Add:

```text
C:\glfw\include
path_to_imgui
path_to_imgui\backends
```

---

# 📌 Configure Linker Directories

Go to:

```text
Project → Build Options → Search Directories → Linker
```

Add:

```text
C:\glfw\lib-mingw-w64
```

---

# 📌 Add Link Libraries

Go to:

```text
Project → Build Options → Linker Settings
```

Add:

```text
glfw3
opengl32
gdi32
```

---

# ▶️ Build & Run

Press:

```text
F9
```

to compile and run the application.

---

# 🧭 How to Use

## 🔍 Zoom
Use the **Mouse Wheel** to zoom in/out.

## ✋ Pan
Hold **Right Mouse Button** and drag.

## 📍 Select Cities
- Click one city as source
- Click another city as destination

The system automatically computes and highlights the shortest path.

---

# 🧠 Core Algorithms

## Dijkstra's Algorithm
Used for shortest path calculation across weighted graph edges.

## Custom Data Structures
The project avoids STL-heavy graph structures and uses:
- Custom MinHeap
- Custom Linked List adjacency representation

---

# 📈 Future Improvements

- Animated route traversal
- Real-world Punjab map overlay
- Search/filter system
- A* pathfinding support
- Multi-route comparison
- Traffic simulation system

---

# 📜 License

This project is created for educational and academic purposes.
