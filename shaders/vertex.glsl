#version 330 core
layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;
//layout (location = 2) in vec2 aTexCoord;

out vec3 fragPosition;
out vec3 normal;
//out vec2 texCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPosition, 1.0);
    fragPosition = vec3(model * vec4(aPosition, 1.0));

    // TODO: move this, better to perform on CPU not GPU
    normal = mat3(transpose(inverse(model))) * aNormal;
//    texCoord = aTexCoord;
}
