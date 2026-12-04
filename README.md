# VisualizationEngine

OpenGL-based visualization and simulation engine for rendering articulated mechanical models driven by Central Pattern Generators (CPGs).

The project is designed around a separation between **kinematic structure**, **visual geometry**, and **control signals**. Models can be loaded from GLB files, while their mechanical properties and CPG-to-joint mappings are defined separately in JSON configuration files.

The current pipeline is:

```text
CPG
 ↓
CPGOutput
 ↓
Mapping
 ↓
Joints
 ↓
KinematicModel
 ↓
World Transforms
 ↓
VisualModel / Mesh
 ↓
GPUMesh
 ↓
OpenGL
```

The architecture is intended to support different articulated models without hardcoding their geometry or joint structure into the rendering code.

---

# Features

- OpenGL 3.3 Core Profile rendering
- Loading articulated models from `.glb` files
- Kinematic hierarchy based on GLB scene nodes
- Separate mechanical joint configuration
- CPG output and signal-to-joint mapping
- Per-node local and world transformations
- Mesh extraction from GLB geometry
- GPU mesh management using VAO/VBO/EBO
- Camera movement and mouse controls
- Basic lighting and shaders
- JSON-based model and mapping configuration

---

# Project Architecture

The project separates the model into several layers.

### GLTFLoader

Loads the GLB file and extracts:

- scene nodes
- node hierarchy
- local position
- local rotation
- local scale
- mesh references
- vertex positions
- normals
- texture coordinates
- indices

The loader produces a `LoadedModel` containing both the kinematic and visual representations.

### KinematicModel

Represents the mechanical structure of the model.

It contains:

- `KinematicNode`
- `Joint`
- parent/child relationships
- local transformations
- calculated world transformations

### VisualModel

Stores the geometry extracted from the GLB file.

A `VisualModel` contains one or more `Mesh` objects.

### GPUMesh

Uploads a `Mesh` to the GPU and manages its OpenGL resources:

```text
Mesh
 ↓
GPUMesh
 ├── VAO
 ├── VBO
 └── EBO
```

### Mapping

Connects CPG output signals to mechanical joints.

A mapping entry defines:

```text
CPG signal → Joint
```

with optional scaling and offset.

For example:

```text
signal 0 → joint 0
signal 1 → joint 1
signal 2 → joint 2
```

This allows the same CPG system to be used with different articulated models.

---

# Configuration Files

The project uses separate configuration files for visual and mechanical information.

## GLB Model

The `.glb` file contains the visual model and its scene hierarchy.

Example:

```text
Body
├── Arm1
│   └── Hand1
├── Arm2
│   └── Hand2
├── Leg1
└── Leg2
```

## Model Configuration

`model.json` defines the mechanical properties of the model, including joints, their types, axes, and limits.

Example structure:

```json
{
    "joints": [
        {
            "name": "Arm1",
            "type": "revolute",
            "axis": "Z",
            "min": -90,
            "max": 90
        }
    ]
}
```

## Mapping Configuration

`mapping.json` defines how CPG signals control joints.

Example:

```json
{
    "mapping": [
        {
            "signal": 0,
            "joint": "Arm1",
            "scale": 1.0,
            "offset": 0.0
        }
    ]
}
```

---

# Dependencies

The project uses several third-party libraries for rendering, mathematics, window management, model loading, and image processing.

## GLFW

**Purpose:** Window creation, input handling, and OpenGL context management.

Official website: [https://www.glfw.org/](https://www.glfw.org/)

## GLAD

**Purpose:** Loading OpenGL functions.

The generated `glad.c` source file must be compiled as part of the project.

## GLM

**Purpose:** Mathematics for vectors, matrices, transformations, and quaternions.

Recommended version: **0.9.9+**

## TinyGLTF v3

**Purpose:** Loading and parsing GLB/glTF model data.

The project uses the TinyGLTF v3 API to access:

- nodes
- meshes
- accessors
- buffer views
- buffers
- vertex attributes
- indices

## stb_image

**Purpose:** Image loading for the current rendering setup.

The implementation is enabled with:

```cpp
#define STB_IMAGE_IMPLEMENTATION
```

## nlohmann/json

**Purpose:** Parsing JSON configuration files such as `model.json` and `mapping.json`.

---

# Project Structure

```text
VisualizationEngine/
│
├── OpenGL/
│   ├── OpenGL.cpp
│   └── shaders/
│       ├── vertex.glsl
│       ├── fragment.glsl
│       ├── vertex_light.glsl
│       └── fragment_light.glsl
│
├── includes/
│   ├── glad/
│   ├── GLFW/
│   ├── glm/
│   ├── tinygltf/
│   └── stb_image.h
│
├── src/
│   ├── glad.c
│   └── tiny_gltf_v3.c
│
├── glb_models/
│   └── *.glb
│
├── json_models/
│   └── *.json
│
├── json_mapping/
│   └── *.json
│
├── textures/
│   └── ...
│
└── README.md
```

---

# Building and Running

The project is currently configured for development in **Visual Studio on Windows**.

Make sure that:

1. GLFW is configured correctly.
2. GLAD is included and `glad.c` is compiled.
3. GLM headers are available.
4. TinyGLTF v3 sources and headers are included.
5. nlohmann/json is available.
6. Required shader files are present.
7. Model and JSON configuration paths point to the correct files.

After building, run the application from Visual Studio.

---

# Current Development Status

### Implemented

- [x] CPG interface and output representation
- [x] CPG implementation
- [x] Kinematic model hierarchy
- [x] Joint representation
- [x] JSON-based joint configuration
- [x] CPG-to-joint mapping
- [x] GLB node hierarchy loading
- [x] GLB mesh loading
- [x] `VisualModel` and `Mesh` representation
- [x] GPU mesh creation with VAO/VBO/EBO
- [x] Rendering of actual GLB geometry
- [x] World transform calculation
- [x] Basic OpenGL lighting
- [x] Camera controls

### In Progress

- [ ] Connect CPG updates to the loaded model
- [ ] Verify and refine joint rotation and pivot handling
- [ ] Complete GLB material and texture support
- [ ] Improve support for different GLB mesh formats
- [ ] Further separate rendering and simulation responsibilities

---

# Design Goals

The main goal of the project is to provide a reusable visualization and simulation layer for articulated mechanical systems.

The model geometry should not be hardcoded into the rendering code. Instead:

```text
GLB
 ↓
Visual representation

model.json
 ↓
Mechanical representation

mapping.json
 ↓
Control configuration

CPG
 ↓
Control signals
```

This makes it possible to replace the model or its control configuration without rewriting the OpenGL rendering code.
