const char* vertexShaderSourceOfMine = "#version 330 core\n"
" layout(location = 0) in vec2 position;\n" //in это просто атрибуты вершин поступающие в вершинный шейдер
""
"void main()\n"
"{\n"
"gl_Position = vec4(position, 0.0, 1.0);\n"
"}\n";

const char* fragmentShaderSourceOfmine = "#version 330 core\n"
"out vec4 daColor;\n"
""
"void main()\n"
"{\n"
"daColor = vec4(1.0, 0.0, 1.0, 1.0);\n"
"}\n";