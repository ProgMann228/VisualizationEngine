
#include "GLTFLoader.h"

#include <iostream>
#include <vector>
#include <cstring>
#include <stdexcept>

#include "tiny_gltf_v3.h"

int findAccessor(const tg3_primitive& primitive, const char* attributeName)
{
    for (uint32_t i = 0; i < primitive.attributes_count; ++i)
    {
        const tg3_str_int_pair& attribute = primitive.attributes[i];
        std::string name(attribute.key.data, attribute.key.len);

        if (name == attributeName)
            return attribute.value;
    }

    return -1;
}

const uint8_t* getAccessorData(const tg3_model& model, int accessorId)
{
    const tg3_accessor& accessor = model.accessors[accessorId];
    const tg3_buffer_view& bufferView = model.buffer_views[accessor.buffer_view];
    const tg3_buffer& buffer = model.buffers[bufferView.buffer];

    return buffer.data.data + bufferView.byte_offset + accessor.byte_offset;
}

size_t getAccessorStride(const tg3_accessor& accessor, const tg3_buffer_view& bufferView)
{
    if (bufferView.byte_stride != 0)
        return bufferView.byte_stride;

    return static_cast<size_t>(tg3_num_components(accessor.type) * tg3_component_size(accessor.component_type));
}

Mesh GLTFLoader::loadMesh(const tg3_model& model, int meshId)
{
    Mesh mesh;

    const tg3_mesh& gltfMesh = model.meshes[meshId];

    for (uint32_t p = 0; p < gltfMesh.primitives_count; ++p)
    {
        const tg3_primitive& primitive = gltfMesh.primitives[p];


        //POSITION
        int positionAccessor = findAccessor(primitive, "POSITION");
        const tg3_accessor& accessor = model.accessors[positionAccessor];

        if (accessor.component_type != TG3_COMPONENT_TYPE_FLOAT || accessor.type != TG3_TYPE_VEC3)
        {
            throw std::runtime_error("Unsupported POSITION format");
        }

        const tg3_buffer_view& bufferView = model.buffer_views[accessor.buffer_view];
        const uint8_t* data = getAccessorData(model, positionAccessor);
        size_t stride = getAccessorStride(accessor, bufferView);

        mesh.vertices.resize(accessor.count);

        for (uint64_t i = 0; i < accessor.count; ++i)
        {
            const uint8_t* vertexData = data + i * stride;

            float x;
            float y;
            float z;

            std::memcpy(&x, vertexData + 0, sizeof(float));
            std::memcpy(&y, vertexData + 4, sizeof(float));
            std::memcpy(&z, vertexData + 8, sizeof(float));

            mesh.vertices[i].position =
                glm::vec3(x, y, z);
        }

        //NORMAL
        int normalAccessor = findAccessor(primitive, "NORMAL");

        if (normalAccessor < 0)
        {
            throw std::runtime_error("Primitive has no NORMAL attribute");
        }

        const tg3_accessor& normal = model.accessors[normalAccessor];

        if (normal.component_type != TG3_COMPONENT_TYPE_FLOAT || normal.type != TG3_TYPE_VEC3)
        {
            throw std::runtime_error("Unsupported NORMAL format");
        }

        const tg3_buffer_view& normalView = model.buffer_views[normal.buffer_view];
        const uint8_t* normalData = getAccessorData(model, normalAccessor);
        size_t normalStride = getAccessorStride(normal, normalView);

        if (normal.count != accessor.count)
        {
            throw std::runtime_error("POSITION and NORMAL counts do not match");
        }

        for (uint64_t i = 0; i < normal.count; ++i)
        {
            const uint8_t* vertexData = normalData + i * normalStride;

            float x;
            float y;
            float z;

            std::memcpy(&x, vertexData + 0, sizeof(float));
            std::memcpy(&y, vertexData + 4, sizeof(float));
            std::memcpy(&z, vertexData + 8, sizeof(float));

            mesh.vertices[i].normal = glm::vec3(x, y, z);
        }

        //TEXCOORD
        int texCoordAccessor = findAccessor(primitive, "TEXCOORD_0");

        if (texCoordAccessor < 0)
        {
            throw std::runtime_error("Primitive has no TEXCOORD_0 attribute");
        }

        const tg3_accessor& texCoord = model.accessors[texCoordAccessor];

        if (texCoord.component_type != TG3_COMPONENT_TYPE_FLOAT || texCoord.type != TG3_TYPE_VEC2)
        {
            throw std::runtime_error("Unsupported TEXCOORD_0 format");
        }

        const tg3_buffer_view& texCoordView = model.buffer_views[texCoord.buffer_view];
        const uint8_t* texCoordData = getAccessorData(model, texCoordAccessor);
        size_t texCoordStride = getAccessorStride(texCoord, texCoordView);

        if (texCoord.count != accessor.count)
        {
            throw std::runtime_error("POSITION and TEXCOORD_0 counts do not match");
        }

        for (uint64_t i = 0; i < texCoord.count; ++i)
        {
            const uint8_t* vertexData = texCoordData + i * texCoordStride;

            float u;
            float v;

            std::memcpy(&u, vertexData + 0, sizeof(float));
            std::memcpy(&v, vertexData + 4, sizeof(float));

            mesh.vertices[i].texCoord = glm::vec2(u, v);
        }

        //INDICES
        if (primitive.mode != TG3_MODE_TRIANGLES)
        {
            throw std::runtime_error("Unsupported primitive mode");
        }

        int indexAccessor = primitive.indices;

        if (indexAccessor < 0)
        {
            throw std::runtime_error("Primitive has no indices");
        }

        const tg3_accessor& indices = model.accessors[indexAccessor];

        if (indices.component_type != TG3_COMPONENT_TYPE_UNSIGNED_SHORT || indices.type != TG3_TYPE_SCALAR)
        {
            throw std::runtime_error("Unsupported index format");
        }

        const tg3_buffer_view& indexView = model.buffer_views[indices.buffer_view];
        const uint8_t* indexData = getAccessorData(model, indexAccessor);
        size_t indexStride = getAccessorStride(indices, indexView);

        mesh.indices.resize(indices.count);

        for (uint64_t i = 0; i < indices.count; ++i)
        {
            const uint8_t* indexPtr = indexData + i * indexStride;
            uint16_t index;

            std::memcpy(&index, indexPtr, sizeof(uint16_t));

            mesh.indices[i] = static_cast<uint32_t>(index);
        }
    }

    std::cout << "Mesh " << meshId
        << ": vertices = " << mesh.vertices.size()
        << ", indices = " << mesh.indices.size()
        << std::endl;

    return mesh;
}

LoadedModel GLTFLoader::load(const std::string& path)
{
    LoadedModel loadedModel;

    KinematicModel& model = loadedModel.kinematic;

    VisualModel& visual = loadedModel.visual;

    // TODO:
    // 1. Загрузить GLB через TinyGLTF v3
    // 2. Найти root node
    // 3. Создать KinematicNode для каждого glTF node
    // 4. Перенести transforms
    // 5. Построить hierarchy
    // 6. Установить root

    tg3_parse_options options;
    tg3_error_stack errors;
    tg3_model gltfModel;

    tg3_parse_options_init(&options);
    tg3_error_stack_init(&errors);

    tg3_error_code result = tg3_parse_file(&gltfModel, &errors, path.c_str(), 10, &options);


    if (result != TG3_OK)
    {
        std::cout << "Failed to load GLB!" << std::endl;

        for (uint32_t i = 0; i < errors.count; i++){
            std::cout << errors.entries[i].message << std::endl;
        }
        tg3_error_stack_free(&errors);

        return loadedModel;
    }

    std::cout << "GLB loaded successfully!" << std::endl;
    std::cout << "Nodes count: " << gltfModel.nodes_count << std::endl;


    //таблица соответствия glTF node ID  →  KinematicNode ID
    std::vector<int> nodeMapping(gltfModel.nodes_count);
    std::vector<int> meshMapping(gltfModel.meshes_count, -1);


    //СОЗДАНИЕ KinematicNode для каждого glTF node
    for (uint32_t i = 0; i < gltfModel.nodes_count; i++)
    {
        const tg3_node& gltfNode = gltfModel.nodes[i];

        std::cout
            << "Node " << i
            << ": "
            << std::string(gltfNode.name.data, gltfNode.name.len)
            << "\n"
            << "  GLTF scale = "
            << gltfNode.scale[0] << ", "
            << gltfNode.scale[1] << ", "
            << gltfNode.scale[2] << "\n"
            << "  has_matrix = "
            << gltfNode.has_matrix
            << "\n";

        int nodeId = model.addNode();
        nodeMapping[i] = nodeId;

        KinematicNode& node = model.getNode(nodeId);

        node.setLocalPosition(
            glm::vec3(
                static_cast<float>(gltfNode.translation[0]),
                static_cast<float>(gltfNode.translation[1]),
                static_cast<float>(gltfNode.translation[2])
            )
        );

        node.setLocalScale(
            glm::vec3(
                static_cast<float>(gltfNode.scale[0]),
                static_cast<float>(gltfNode.scale[1]),
                static_cast<float>(gltfNode.scale[2])
            )
        );

        node.setLocalRotation(
            glm::quat(
                static_cast<float>(gltfNode.rotation[3]),
                static_cast<float>(gltfNode.rotation[0]),
                static_cast<float>(gltfNode.rotation[1]),
                static_cast<float>(gltfNode.rotation[2])
            )
        );

        node.setName(std::string(
                gltfNode.name.data,
                gltfNode.name.len
            )
        );

        if (gltfNode.mesh >= 0)
        {
            int gltfMeshId = gltfNode.mesh;

            if (meshMapping[gltfMeshId] < 0)
            {
                Mesh mesh = loadMesh(gltfModel, gltfMeshId);
                meshMapping[gltfMeshId] = visual.addMesh(mesh);
            }

            node.setMeshId(meshMapping[gltfMeshId]);
        }

        std::cout
            << "Node " << i
            << ": name = '"
            << std::string(gltfNode.name.data, gltfNode.name.len)
            << "', mesh = "
            << gltfNode.mesh
            << std::endl;

    }

    //НАХОДИМ root node
    std::vector<bool> isChild(gltfModel.nodes_count, false);

    for (uint32_t i = 0; i < gltfModel.nodes_count; i++)
    {
        const tg3_node& node = gltfModel.nodes[i];

        for (uint32_t j = 0; j < node.children_count; j++)
        {
            int childId = node.children[j];
            isChild[childId] = true;
        }
    }
    
    int rootGLTFNode = -1;

    for (uint32_t i = 0; i < gltfModel.nodes_count; i++)
    {
        if (!isChild[i])
        {
            rootGLTFNode = static_cast<int>(i);
            break;
        }
    }

    //std::cout << rootGLTFNode;

    if (rootGLTFNode < 0)
    {
        std::cout << "Failed to find root node!" << std::endl;

        tg3_model_free(&gltfModel);
        tg3_error_stack_free(&errors);

        return loadedModel;
    }
    model.setRoot(nodeMapping[rootGLTFNode]);


    //строим иерархию parent -> children
    for (uint32_t i = 0; i < gltfModel.nodes_count; i++)
    {
        const tg3_node& node = gltfModel.nodes[i];
        int parentNodeId = nodeMapping[i];

        for (uint32_t j = 0; j < node.children_count; j++)
        {
            int childGLTFNodeId = node.children[j];
            int childNodeId = nodeMapping[childGLTFNodeId];

            model.attachNode(parentNodeId, childNodeId);
        }
    }

    tg3_model_free(&gltfModel);
    tg3_error_stack_free(&errors);


    return loadedModel; 
}