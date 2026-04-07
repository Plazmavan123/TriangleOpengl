#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>


extern const char* vertexShaderSourceOfMine;
extern const char* fragmentShaderSourceOfmine;



void sayHiToOpenGL() {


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

        //1     2     ( пояснение почему именно 5 в шаге. Потому что мы отступаем на 5 элементов к началу следующих координат начиная с первой цифры)
        -0.5f,  0.5f, //0  (координаты)
        //3   4    5
        1.0f,0.0f,0.0f, //Цвет

        -0.5f, -0.5f, //1
         1.0f,0.0f,0.0f,

         0.5f, -0.5f, //2
         1.0f,0.0f,0.0f,

         0.5f,  0.5f, //3
         1.0f,0.0f,0.0f,


    };

    GLuint megaGigaBufferIDOfMine; // так это просто блять айдишник буфера оказывается. Типо для того чтобы сгенерить буфер с таким айдишником

    //Буфер это штука, с помощью которой на видюху данные отправляются. Такой контейнер с данными по типу абстрактной переменной

    glGenBuffers(1, &megaGigaBufferIDOfMine);
    glBindBuffer(GL_ARRAY_BUFFER, megaGigaBufferIDOfMine); //тут происходит привязка. Просто привязка. Как камешек к воздушному шарику привязать так и мы привязали наш созданный буфер с id megaGigaBufferIDOfMine к GL_ARRAY_BUFFER

    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW); // Что же тут происходит? По факту просто заполняем буфер который привязан к нашему шарику (GL_ARRAY_BUFFER) заполняем наше единственный буфер megaGigaBufferIDOfMine. OpenGL такой в этой функции спрашивает: в какой буфер ты хочешь чтобы я кинул данные? И я ему отвечаю : тот который привязан к GL_ARRAY_BUFFER. Потом он спрашивает, сколько данных послать на видеокарту? Потом спрашивает какие данные надо дать. Потом спрашивает как это дело использовать. На что я отвечаю что ты можешь закинуть их очень далеко в глубокий удаленный уголок моей видеокарты, записать их разок, но потом быстро считывать.

    glEnableVertexAttribArray(0); // включаем атрибут позиции для наших вертексов. Говорю "Включи мне обработку данных которые я поместил в буфер"
    // теперь нам надо описать данные которые мы добавили. 
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 5, 0); // 0 - вершинный шейдер(а именно канал по которому данные будут отправляться из буфера в шейдер), 2 - количество флоатов на точку, дальше тип массива, не нормализованный, дальше он спрашивает про шаг, на что мы ему говорим. Шагом будет размер флоата * 5. Почему на пять? Потому что

    //Включаем обработку цвета вертексов
    glEnableVertexAttribArray(1);

    //Теперь для первого атрибута( цвета) опишем как его интерпретировать ( как было с позицией) 
    // но важное отличие. Теперь последний атрибут мы делаем (char*) (sizeof(float) * 2). Почему? Потому что наш цвет начинается
    // с третьей позиции. С третьего числа флоат. Поэтому это как бы мы говорим "Отступи мне первые две цифры и начинай счит
    //ывать с третьей. Почему тут какой-то конченный указатель? Потому что так хочет АПИ и больше не почему.
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (char*)(sizeof(float) * 2));

    //делаем буфер вершин, чтобы убрать повторы точек. Именно в порядке, в котором это всё написанно в этом массиве
    // всё будет отрисовываться. В данном случае в последовательности точек 0 (-0.5f,  0.5f), 1 (-0.5f, -0.5f), 2(0.5f, -0.5f,)
    // и т.д.
    GLushort indecesarr[] = { 0,1,2, 2,3,0 };

    GLuint indexBufferID;

    glGenBuffers(1, &indexBufferID);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBufferID);

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indecesarr), indecesarr, GL_STATIC_DRAW);


};

void initializationOfOpenGLVersion() {

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

};


int main() {
    glfwInit();


    initializationOfOpenGLVersion();
    
    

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
    glShaderSource(vertexShader, 1, &vertexShaderSourceOfMine, NULL);
    glCompileShader(vertexShader);

    //фрагмент шейдер - такая же маленькая программа, которая определяет цвета 

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSourceOfmine, NULL);
    glCompileShader(fragmentShader);


    // Программа - это то, что объединяет шейдеры 
    GLuint program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);

    //склеиваем два наших шейдера перед этим присоединив их
    glLinkProgram(program);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    sayHiToOpenGL();
   

    while (!glfwWindowShouldClose(window)) {


        glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glBindVertexArray(VAO);

        //говорим чтобы использовали нашу программу для отрисовки
        glUseProgram(program);
        //glDrawArrays(GL_TRIANGLES, 0, 6);     
        


        //читаем индексы из буфера indexBufferID
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, NULL); 
        
        glfwPollEvents();
        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}