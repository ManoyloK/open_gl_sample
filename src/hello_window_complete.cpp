// #include <glad/gl.h>
// #include <GLFW/glfw3.h>

// #include <iostream>
// using namespace std;

// void framebufferSizeCallback(GLFWwindow *window, int width, int height);
// void processInput(GLFWwindow *window);

// const char *vertexShaderSource = "#version 330 core\n"
//                                  "layout(location = 0) in vec3 aPos;\n"
//                                  "void main()\n"
//                                  "{\n"
//                                  "    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
//                                  "}\n";

// const char *fragmentShaderSource = "#version 330 core\n"
//                                    "out vec4 FragColor;\n"
//                                    "void main()\n"
//                                    "{\n"
//                                    "    FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
//                                    "}\n";

// int main()
// {

//     glfwInit();

//     glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
//     glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
//     glfwWindowHint(GLFW_OPENGL_ANY_PROFILE, GLFW_OPENGL_CORE_PROFILE);
//     glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

//     GLFWwindow *window = glfwCreateWindow(800, 800, "OpenGl", NULL, NULL);

//     if (window == NULL)
//     {
//         cout << "Failed to create window!";
//         glfwTerminate();
//         return -1;
//     }

//     glfwMakeContextCurrent(window);

//     if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
//     {
//         cout << "Failed to initialize GLAD";
//         glfwDestroyWindow(window);
//         glfwTerminate();
//         return -1;
//     }

//     glViewport(0, 0, 800, 800);

//     glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

//     float vertices[] = {
//         -0.5f, -0.5f, 0.0f, // left
//         0.5f, -0.5f, 0.0f,  // right
//         0.0f, 0.5f, 0.0f    // top
//     };

//     unsigned int VAO;
//     glGenVertexArrays(1, &VAO);

//     glBindVertexArray(VAO);

//     unsigned int VBO;
//     glGenBuffers(1, &VBO);

//     glBindBuffer(GL_ARRAY_BUFFER, VBO);

//     glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

//     unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);

//     glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
//     glCompileShader(vertexShader);

//     int success;
//     char infoLog[512];
//     glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

//     if (!success)
//     {
//         glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
//         cout << "Error compiling vertex shader :" << infoLog << endl;
//     }

//     unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

//     glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
//     glCompileShader(fragmentShader);

//     glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);

//     if (!success)
//     {
//         glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
//         cout << "Error compiling fragment shader :" << infoLog << endl;
//     }

//     unsigned int shaderProgram = glCreateProgram();

//     glAttachShader(shaderProgram, vertexShader);
//     glAttachShader(shaderProgram, fragmentShader);
//     glLinkProgram(shaderProgram);

//     glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
//     if (!success)
//     {
//         glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
//         cout << "Error linking program shader :" << infoLog << endl;
//     }

//     glDeleteShader(vertexShader);
//     glDeleteShader(fragmentShader);

//     glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
//     glEnableVertexAttribArray(0);

//     while (!glfwWindowShouldClose(window))
//     {
//         processInput(window);

//         glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
//         glClear(GL_COLOR_BUFFER_BIT);

//         glUseProgram(shaderProgram);
//         glBindVertexArray(VAO);
//         glDrawArrays(GL_TRIANGLES, 0, 3);

//         glfwSwapBuffers(window);
//         glfwPollEvents();
//     }

//     glfwDestroyWindow(window);
//     glfwTerminate();
//     return 0;
// }

// void framebufferSizeCallback(GLFWwindow *window, int width, int height)
// {
//     glViewport(0, 0, width, height);
// }

// void processInput(GLFWwindow *window)
// {
//     if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
//     {
//         glfwSetWindowShouldClose(window, true);
//     }
// }