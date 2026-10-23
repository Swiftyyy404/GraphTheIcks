#define GLAD_GL_IMPLEMENTATION

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <iostream>
#include <glm/glm.hpp>             
#include <glm/gtc/matrix_transform.hpp> 
#include <glm/gtc/type_ptr.hpp>


GLFWwindow *window = nullptr;

constexpr float W = 50.0f;
constexpr float H = 80.0f;
struct Rectangle {
    float x, y;
};
struct State {
    std::vector<Rectangle> rectangles;

    void add(float x, float y) {
        rectangles.push_back(Rectangle{x, y});
    }

    void moveX(float x) {
        for (auto& r : rectangles) {
            r.x += x;
        }
    }
    void moveY(float x) {
        for (auto& r : rectangles) {
            r.y += x;
        }
    }
};

constexpr const char* VertexShader = R"(
    #version 330 core
    layout(location = 0) in vec2 aPos;

    uniform mat4 model;
    uniform mat4 projection;

    void main() {
        gl_Position = projection * model * vec4(aPos, 0.0, 1.0);
    }
)";

constexpr const char* FragShader = R"(
    #version 330 core

    out vec4 color;
    void main() {
        color = vec4(1.0, 0.5, 0.2, 1.0);
    }
)";


void render(const State& S, unsigned int shaderProgram,
            unsigned int VAO) {
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);

    glm::mat4 projection =
        glm::ortho(0.0f, 800.0f, 600.0f, 0.0f, -1.0f, 1.0f);

    int projectionLoc =
        glGetUniformLocation(shaderProgram, "projection");
    int modelLoc =
        glGetUniformLocation(shaderProgram, "model");

    glUniformMatrix4fv(
        projectionLoc, 1, GL_FALSE, glm::value_ptr(projection)
    );

    for (const Rectangle& r : S.rectangles) {
        glm::mat4 model(1.0f);
        model = glm::translate(model, glm::vec3(r.x, r.y, 0.0f));
        model = glm::scale(model, glm::vec3(W, H, 1.0f));

        glUniformMatrix4fv(
            modelLoc, 1, GL_FALSE, glm::value_ptr(model)
        );

        glDrawArrays(GL_TRIANGLES, 0, 6);
    }

    glBindVertexArray(0);
}

int main() {
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    window = glfwCreateWindow(800, 600, "Meow", NULL, NULL);
    glfwMakeContextCurrent(window);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        std::cout << "Failed to load glad\n";
        return 0;
    }


    float vertices[] = {
        0.0f, 0.0f,
        1.0f, 0.0f,
        0.0f, 1.0f,

        1.0f, 0.0f,
        1.0f, 1.0f,
        0.0f, 1.0f
    };  

    unsigned int VBO;
    glGenBuffers(1, &VBO);  
    glBindBuffer(GL_ARRAY_BUFFER, VBO);  
    glBufferData(GL_ARRAY_BUFFER, sizeof vertices, vertices, GL_STATIC_DRAW);

    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glVertexAttribPointer(
        0,                  
        2,                 
        GL_FLOAT,          
        GL_FALSE,          
        2 * sizeof(float), 
        (void*)0           
    );

    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &VertexShader, nullptr);
    glCompileShader(vertex);

    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &FragShader, nullptr);
    glCompileShader(fragment);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertex);
    glAttachShader(shaderProgram, fragment);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    State S;
    S.add(0, 0);

    while(!glfwWindowShouldClose(window)) {
        glfwSwapBuffers(window);
        glfwPollEvents();    

        // prev = get_current_time(); 

        render(S, shaderProgram, VAO);

        // update()

        // next = get_current_time(); 
        // dt <- next - prev



        glfwWaitEventsTimeout(0.01);
    }

    glfwTerminate();
}

// 10^8 per 1 second



/*
    while (true) {
        prev <- next
        S <- current state
        render(S)

        handle_input() 
        next <- get_time()
        
        dt = next - cur
        update(S, dt) // updates will depend on the inputs
    }

*/