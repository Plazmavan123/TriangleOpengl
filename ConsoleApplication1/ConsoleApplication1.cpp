#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec2 aPos;\n"
"void main() {\n"
"   gl_Position = vec4(aPos, 0.0, 1.0);\n"
"}\0";

const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main() {\n"
"   FragColor = vec4(1.0, 0.5, 0.2, 1.0);\n"
"}\0";


int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    
    

    GLFWwindow* window = glfwCreateWindow(800, 600, "Test", nullptr, nullptr);
    if (!window) {
        std::cerr << "Window creation failed" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "GLAD init failed" << std::endl;
        return -1;
    }

    glViewport(0, 0, 800, 600);
    
    GLfloat verts[] = {

       /*
       
       
       
       
        0.0f, 0.0f,
        1.0f, 1.0f,
        -1.0f, 1.0f,



        0.0f, 0.0f,
        -1.0f, -1.0f,
        1.0f, -1.0f,
        
        0.0f, 0.0f,
        1.0f, -1.0f,
        1.0f, 1.0f,
       
       треугольники
       
       */
        
        -0.5f,  0.5f,
        -0.5f, -0.5f,
         0.5f, -0.5f,
       
         0.5f, -0.5f,
         0.5f,  0.5f,
        -0.5f,  0.5f,


    };

    /*Объект массива вершин.Нужен ровно для того же, для чего нужен буфер вершин : для того, чтобы хранить данные.
    Только не про сами вершини и их координаты, а про то, как их читать. Дальше будут настройки этого:
     glEnableVertexAttribArray(0);
      glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
      вот именно это и хранится в ВАО
    */
    GLuint VAO;

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    //Вертекс шейдер - маленькая программа, которая нужна чтобы понять где рисовать пиксели на экране (точки и т.д. в нужных координатах)
    
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    //фрагмент шейдер - такая же маленькая программа, которая определяет цвета 

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);


    // Программа - это то, что объединяет шейдеры 
    GLuint program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);

    //склеиваем два наших шейдера перед этим присоединив их
    glLinkProgram(program);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);


    GLuint megaGigaBufferIDOfMine; // так это просто блять айдишник буфера оказывается. Типо для того чтобы сгенерить буфер с таким айдишником

    //Буфер это штука, с помощью которой на видюху данные отправляются. Такой контейнер с данными по типу абстрактной переменной

    glGenBuffers(1, &megaGigaBufferIDOfMine);
    glBindBuffer(GL_ARRAY_BUFFER, megaGigaBufferIDOfMine); //тут происходит привязка. Просто привязка. Как камешек к воздушному шарику привязать так и мы привязали наш созданный буфер с id megaGigaBufferIDOfMine к GL_ARRAY_BUFFER
    
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW); // Что же тут происходит? По факту просто заполняем буфер который привязан к нашему шарику (GL_ARRAY_BUFFER) заполняем наше единственный буфер megaGigaBufferIDOfMine. OpenGL такой в этой функции спрашивает: в какой буфер ты хочешь чтобы я кинул данные? И я ему отвечаю : тот который привязан к GL_ARRAY_BUFFER. Потом он спрашивает, сколько данных послать на видеокарту? Потом спрашивает какие данные надо дать. Потом спрашивает как это дело использовать. На что я отвечаю что ты можешь закинуть их очень далеко в глубокий удаленный уголок моей видеокарты, записать их разок, но потом быстро считывать.
    
    glEnableVertexAttribArray(0); // включаем атрибут позиции для наших вертексов. Говорю "Включи мне обработку данных которые я поместил в буфер"
    // теперь нам надо описать данные которые мы добавили. 
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0); // 0 - вершинный шейдер(а именно канал по которому данные будут отправляться из буфера в шейдер), 2 - количество флоатов на точку, дальше тип массива, не нормализованный, дальше пока не важно


    while (!glfwWindowShouldClose(window)) {


        glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glBindVertexArray(VAO);

        //говорим чтобы использовали нашу программу для отрисовки
        glUseProgram(program);
        glDrawArrays(GL_TRIANGLES, 0, 6);        
        glfwPollEvents();
        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
