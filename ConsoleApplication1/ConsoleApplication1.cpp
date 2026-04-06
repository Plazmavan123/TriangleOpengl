#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

using namespace std;

const char* vertexShaderSource = "#version 330 core\n" //непонятная хуйня с шейдерами которую я просто скопировал, потому что так сказал мастер в уроке
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";
//Fragment Shader source code
const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(0.8f, 0.3f, 0.02f, 1.0f);\n"
"}\n\0";


int main() {

    glfwInit(); //инициализация

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); // подсказка для glfw какую версию мы используем( Например 3.3 . Чтобы это указать в мажорной версии указываем 3(первая цифра) а в минорной тоже(вторая цифра после точки в версии)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); //профиль opengl

    float vertises[] = { //передаем координаты вершин
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        0.0f, 0.5f, 0.0f,
    };

   GLFWwindow* window =  glfwCreateWindow(800, 800, "First Window", NULL, NULL); // создаем окно с параметрами 

    if (window == NULL) // если окно не смогло открыться
    {
        cout << "Error: can not create a window" << endl;
        glfwTerminate(); //убиваем окно и возвращаем ошибку
        return -1;
    }

    glfwMakeContextCurrent(window); // показываем какое конкретно окно будем эксплуатировать

    gladLoadGL(); //подгружаем функции opengl

    glViewport(0,0, 800,800); // говорим opengl где ему рендерить 

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER); //делаем пустой шейдер для точек(вертексов)
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL); /*заполняем наш, созданный строкой ранее,
    пустой шейдер тем что писал
    ось в самом верху(та непонятная хуйня), потом аргументы функции:
    1)vertexShader - наш новый шейдер, в который надо запхать нужный код из непонятной хуйни
    2) 1- число строк кода ( там сверху на самом деле всего одна строка кода разбитая через \n) и именно это говно
    мы пихаем в наш шейдер
    3) ссылка на это говно которое надо впихнуть
    4) длинна строки, если NULL, то оно само определеит длинну*/ 
    glCompileShader(vertexShader); // переводит мой шейдер, на язык, который понимает видюха (машинный код)

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER); /*то же что и выше, только теперь 
    фрагментный шейдер ( тот который нужен чтобы цвет отрисовывать)*/
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);


    unsigned int shaderProgram = glCreateProgram(); // делеаем шейдерную программу (готовая прога для того чтобы скормить ее видеокарте. Пока пустая.
    glAttachShader(shaderProgram, vertexShader);// крепим на нашу программу скомпилированный в машинный код вертекс шейдер
    glAttachShader(shaderProgram, fragmentShader); // то же, но фрагмент шейдерп

    glLinkProgram(shaderProgram);// генерирует блять мать его финальный код и кидает его на видюху, АЛЛЕЛУЯ

    glDeleteShader(vertexShader); // убираем шейдеры, потому что они уже вшиты в программу и больше не нужны( они остануться там где должны быть)
    glDeleteShader(fragmentShader);


    /*Теперь нам надо передать данные с ЦП, на видеокарту, для этого будем использовать буфферы
    но не передний и задний, как раньше делали для смены цвета*/

    unsigned int VAO,VBO; //Vertex Buffer Object


    glGenVertexArrays(1, &VAO);




    glGenBuffers(1, &VBO); // создаем буфер, но пока в нем нет ничего
    
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO); //привязываем наш созданный буфер. Буквально говорим, что все дальнейшие команды, которые будут для типа GL_ARRAY_BUFFER относится к нашему буферу VBO

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertises), vertises, GL_STATIC_DRAW);//Добавляем данные наших вершин в буффер. GL_STATIC_DRAW означает что мы будем использовать это всё для отрисовки чего-то на экране

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);




    glClearColor(0.07f, 0.13f, 0.17f, 1.0f); // подготавливаем смену цвета в окне на другой. Просто подготавливаем задний буфер указывая ему цвет

    glClear(GL_COLOR_BUFFER_BIT); // я так понимаю что тут мы очищаем буфер цветовой задний чтобы дальше его поменять 

    glfwSwapBuffers(window); // меняем буферы чтобы цвет показался

    while (!glfwWindowShouldClose(window)) // Пока окно не должно быть закрыто
    {
        glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glfwSwapBuffers(window);
        glfwPollEvents(); /* это функция, 
        которая опрашивает и обрабатывает все события, накопившиеся у окна с 
        момента последнего вызова.Без неё твоё окно "зависнет": не будет реагировать на нажатия клавиш,
        движение мыши, кнопку закрытия — вообще ни на что.
        
        */  
    }



    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}