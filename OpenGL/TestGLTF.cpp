#include <iostream>
#include <fstream>

#include "tiny_gltf_v3.h"

/*
int main()
{
    const char* path =
        R"(B:\repos\VisualizationEngine\glb_models\Test_model.glb)";

    // Проверяем, что файл существует
    std::ifstream file(path, std::ios::binary);

    if (!file.is_open())
    {
        std::cout << "C++ cannot open the file!" << std::endl;
        return 1;
    }

    std::cout << "C++ can open the file!" << std::endl;
    file.close();


    // Загружаем GLB
    tg3_parse_options options;
    tg3_error_stack errors;
    tg3_model model;

    tg3_parse_options_init(&options);
    tg3_error_stack_init(&errors);

    tg3_error_code result = tg3_parse_file(
        &model,
        &errors,
        path,
        10,
        &options
    );

    if (result != TG3_OK)
    {
        std::cout << "Failed to load GLB!" << std::endl;

        for (uint32_t i = 0; i < errors.count; i++)
        {
            std::cout << errors.entries[i].message << std::endl;
        }

        tg3_error_stack_free(&errors);
        return 1;
    }

    std::cout << "GLB loaded successfully!" << std::endl;


    // Выводим информацию о nodes
    std::cout << "\nNodes count: " << model.nodes_count << std::endl;

    for (uint32_t i = 0; i < model.nodes_count; i++)
    {
        const tg3_node& node = model.nodes[i];

        std::cout << "\nNode " << i << std::endl;

        std::cout << "  Name: ";
        if (node.name.data != nullptr)
            std::cout.write(node.name.data, node.name.len);
        else
            std::cout << "<unnamed>";
        std::cout << std::endl;

        std::cout << "  Mesh: " << node.mesh << std::endl;

        std::cout << "  Children count: "
            << node.children_count
            << std::endl;

        for (uint32_t j = 0; j < node.children_count; j++)
        {
            std::cout << "    Child: "
                << node.children[j]
                << std::endl;
        }

        std::cout << "  Translation: "
            << node.translation[0] << ", "
            << node.translation[1] << ", "
            << node.translation[2]
            << std::endl;

        std::cout << "  Scale: "
            << node.scale[0] << ", "
            << node.scale[1] << ", "
            << node.scale[2]
            << std::endl;
    }


    tg3_model_free(&model);
    tg3_error_stack_free(&errors);

    return 0;
}*/