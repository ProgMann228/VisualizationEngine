
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define TINYGLTF3_ENABLE_FS
#include "tiny_gltf_v3.h"
#include "tinygltf_json_c.h"

#include "CameraClass.h"
#include "Shader.h"
#include "CPG.h"
#include "Mapping.h"
#include "GLTFLoader.h"
#include "ModelLoader.h"
#include "MappingLoader.h"
#include "GPUMesh.h"

Camera* camera = new Camera();

bool keys[1024];

GLfloat deltaTime = 0.0f;	// Время, прошедшее между последним и текущим кадром
GLfloat lastFrame = 0.0f;  	// Время вывода последнего кадра

GLfloat lastX = 400, lastY = 300;
bool firstMouse = true;


void key_callback(GLFWwindow* window, int key, int scancode, int action, int mode) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);    

    if (action == GLFW_PRESS)
        keys[key] = true;
    else if (action == GLFW_RELEASE)
        keys[key] = false;
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    GLfloat xoffset = xpos - lastX;
    GLfloat yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    camera->ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera->ProcessMouseScroll(yoffset);
}

void do_movement()
{
    // Camera controls
  GLfloat cameraSpeed = 5.0f * deltaTime;
    if (keys[GLFW_KEY_W])
        camera->ProcessKeyboard(FORWARD, deltaTime);
    if (keys[GLFW_KEY_S])
        camera->ProcessKeyboard(BACKWARD, deltaTime);
    if (keys[GLFW_KEY_A])
        camera->ProcessKeyboard(LEFT, deltaTime);
    if (keys[GLFW_KEY_D])
        camera->ProcessKeyboard(RIGHT, deltaTime);
    if (keys[GLFW_KEY_R])
        camera->ProcessKeyboard(UP, deltaTime);
    if (keys[GLFW_KEY_F])
        camera->ProcessKeyboard(DOWN, deltaTime);
}

/*
void printHierarchy(const KinematicModel& model, int nodeId, int depth)
{
    const KinematicNode& node = model.getNode(nodeId);

    for (int i = 0; i < depth; i++)
        std::cout << "    ";

    std::cout << "Node " << nodeId << std::endl;

    for (int childId : node.getChildren())
    {
        printHierarchy(
            model,
            childId,
            depth + 1
        );
    }
}
*/

int main() {

    CPG cpg(10);

    //TECT НОВОЙ АРХИТЕКТУРЫ

    ModelLoader loader;
    MappingLoader mapping_loader;

    LoadedModel loadedModel = loader.load(
        "B:\\repos\\VisualizationEngine\\glb_models\\dog.glb",
        "B:\\repos\\VisualizationEngine\\json_models\\dog.json"
    );


    KinematicModel& model = loadedModel.kinematic;
    VisualModel& visual = loadedModel.visual;

    Mapping mapping = mapping_loader.load("B:\\repos\\VisualizationEngine\\json_mapping\\dog_mapping.json", model);

    CPGOutput output;

    output.values = {
        10.0f,
        20.0f,
        30.0f,
        40.0f,
        50.0f,
        60.0f
    };

    //mapping.apply(output, model);

    for (int i = 0; i < model.getJointCount(); ++i)
    {
        const Joint& joint = model.getJoint(i);

        std::cout
            << "Joint "
            << i
            << " ("
            << joint.getName()
            << ") = "
            << joint.getValue()
            << std::endl;
    }

    std::cout << "Mapping loaded: " << mapping.getEntryCount() << " entries" << std::endl;
    std::cout << "Nodes: " << model.getNodeCount() << std::endl;
    std::cout << "Joints: " << model.getJointCount() << std::endl;

    for (int i = 0; i < model.getNodeCount(); ++i)
    {
        const KinematicNode& node = model.getNode(i);

        std::cout
            << "Node "
            << node.getId()
            << ": "
            << node.getName()
            << ", jointId = "
            << node.getJointId()
            << std::endl;
    }

    for (int i = 0; i < model.getJointCount(); ++i)
    {
        const Joint& joint = model.getJoint(i);

        std::cout
            << "Joint "
            << joint.getId()
            << ": "
            << joint.getName()
            << ", min = "
            << joint.getMinValue()
            << ", max = "
            << joint.getMaxValue()
            << std::endl;
    }
    
    //initialize GLFW
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    //create window
    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL", nullptr, nullptr);
    if (window == nullptr)
    {
	    std::cout << "Failed to create GLFW window" << std::endl;
	    glfwTerminate();
	    return -1;
    }

    //create context
    glfwMakeContextCurrent(window);
    //захват мыши
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

   
    //Соединяем GLAD и GLFW, чтобы GLAD смог получить адреса функций OpenGL
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to init GLAD\n";
        return -1;
    }

    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;

    std::vector<std::unique_ptr<GPUMesh>> gpuMeshes;

    for (int i = 0; i < visual.getMeshCount(); ++i)
    {
        gpuMeshes.push_back(std::make_unique<GPUMesh>(visual.getMesh(i)));
    }

    Shader* shader = new Shader("shaders/vertex.glsl", "shaders/fragment.glsl");
    Shader* light_shader = new Shader("shaders/vertex_light.glsl", "shaders/fragment_light.glsl");


    int width, height;
    //спрашиваем у GLFW размеры окна
    glfwGetFramebufferSize(window, &width, &height);
    //сообщаем OpenGL об этом размере
    glViewport(0, 0, width, height);
     //передаем ф-ю обратного вызова в glfw
    glfwSetKeyCallback(window, key_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);


    float vertices[] = {
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,

    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
    };
    

    GLuint VBO;
    glGenBuffers(1, &VBO);

    //создаем vao
    GLuint VAO;
    glGenVertexArrays(1, &VAO);

    //привязываем Vao
    glBindVertexArray(VAO);

    // Копируем наши вершины в буфер для OpenGL
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);


    //ТЕКСТУРЫ
    //создаем объект текстуры
    GLuint texture;
    glGenTextures(1, &texture);

    glBindTexture(GL_TEXTURE_2D, texture);

    //загружаем картинку
    int width2, height2, channels;

    stbi_set_flip_vertically_on_load(true);

    unsigned char* image = stbi_load(
        "textures/images.jpg",
        &width2,
        &height2,
        &channels,
        STBI_rgb
    );
    if (!image)
        std::cout << "Failed to load texture\n";

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    //генерируем текстуру
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width2, height2, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Устанавливаем указатели на вершинные атрибуты 
    // Атрибут с координатами
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)0);
    glEnableVertexAttribArray(0);
    //  Атрибут нормали
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);

    //Отвязываем VAO
    glBindVertexArray(0);

    //освобождение памяти и отвязка текстур
    stbi_image_free(image);
    glBindTexture(GL_TEXTURE_2D, 0);
   
    //включаем проверку глубины
    glEnable(GL_DEPTH_TEST);
    
    //считываем из шейдера объекта
    GLint modelLoc = glGetUniformLocation(shader->Program, "model");
    GLint viewLoc = glGetUniformLocation(shader->Program, "view");
    GLint projectionLoc = glGetUniformLocation(shader->Program, "projection");
    GLint objectColorLoc = glGetUniformLocation(shader->Program, "objectColor");
    GLint lightColorLoc = glGetUniformLocation(shader->Program, "lightColor");
    GLint lightPosLoc = glGetUniformLocation(shader->Program, "lightPos");
    GLint viewPosLoc = glGetUniformLocation(shader->Program, "viewPos");


    //считываем из шейдера освещения
    GLint lightModelLoc = glGetUniformLocation(light_shader->Program, "model");
    GLint lightViewLoc = glGetUniformLocation(light_shader->Program, "view");
    GLint lightProjLoc = glGetUniformLocation(light_shader->Program, "projection");


    //Создаем новый VAO для освещения 
    GLuint lightVAO;
    glGenVertexArrays(1, &lightVAO);
    glBindVertexArray(lightVAO);
    // Так как VBO объекта-контейнера уже содержит все необходимые данные, то нам нужно только связать с ним новый VAO 
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    // Настраиваем атрибуты (нашей лампе понадобятся только координаты вершин)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    for (int i = 0; i < model.getNodeCount(); ++i)
    {
        const KinematicNode& node = model.getNode(i);

        glm::vec3 position = node.getLocalPosition();
        glm::vec3 scale = node.getLocalScale();

        std::cout
            << node.getName()
            << " | position = "
            << position.x << ", "
            << position.y << ", "
            << position.z
            << " | scale = "
            << scale.x << ", "
            << scale.y << ", "
            << scale.z
            << std::endl;
    }

  //до тех пор пока не скажем GLFW остановиться
    while (!glfwWindowShouldClose(window)) {
        
        glClearColor(0.1f, 0.1f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        //время, затраченное на визуализацию последнего выведенного кадра
        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glm::mat4 trans = glm::mat4(1.0f);;       //создаем матрицу трансформации
        glm::mat4 view = glm::mat4(1.0f);        //матрица вида
        view = camera->GetViewMatrix();
        glm::mat4 projection = glm::mat4(1.0f);        //матрица перспективной проекции
        projection = glm::perspective(camera->GetFov(), (float)width / (float)height, 0.1f, 100.0f);

        // создаем матрицу модели для лампы
        glm::mat4 lightModel = glm::mat4(1.0f);;
        glm::vec3 lightPos(1.2f, 10.0f, 5.0f);

        lightModel = glm::mat4(1.0f);
        lightModel = glm::translate(lightModel, lightPos);
        lightModel = glm::scale(lightModel, glm::vec3(0.2f));

        // создаем матрицу модели для пола
        glm::mat4 floorModel = glm::mat4(1.0f);
        floorModel = glm::translate(floorModel, glm::vec3(0.0f, -2.0f, 0.0f));
        floorModel = glm::scale(floorModel, glm::vec3(500.0f, 0.2f, 500.0f));

       
        // Активируем шейдерную программу освещения
        light_shader->Use();

        glUniformMatrix4fv(lightModelLoc, 1, GL_FALSE, glm::value_ptr(lightModel));
        glUniformMatrix4fv(lightViewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(lightProjLoc, 1, GL_FALSE, glm::value_ptr(projection));

        glBindVertexArray(lightVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);


        // Активируем шейдерную программу объекта
        shader->Use();

        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
        glUniform3f(lightPosLoc, lightPos.x, lightPos.y, lightPos.z);
        glUniform3f(viewPosLoc, camera->GetCameraPos().x, camera->GetCameraPos().y, camera->GetCameraPos().z);

        glUniform3f(lightColorLoc, 1.0f, 1.0f, 1.0f);


        //передаем матрицы пола в шейдер
        glUniform3f(objectColorLoc, 0.136f, 0.1f, 0.452f);
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(floorModel));

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);


        // Обновляем мировые трансформации кинематической модели
        model.updateTransforms();

        // Цвет модели
        glUniform3f(objectColorLoc, 0.5f, 0.5f, 0.5f);

        for (int i = 0; i < model.getNodeCount(); ++i)
        {
            const KinematicNode& node = model.getNode(i);
            glm::mat4 transform = model.getWorldTransform(i);
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(transform));

            int meshId = node.getMeshId();

            if (meshId >= 0)
            {
                gpuMeshes[meshId]->draw();
            }
        }

        float time = glfwGetTime();
      
        static int frameCounter = 0;
        frameCounter++;

        glBindVertexArray(0);
        
        // Проверяем события и вызываем функции обратного вызова.
        glfwPollEvents();
        do_movement();
        glfwSwapBuffers(window);
    }

    //очистим выделенные ресурсы
    glfwTerminate();
    delete camera;
    delete shader;
    delete light_shader;

    return 0;
}

