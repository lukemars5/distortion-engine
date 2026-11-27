#version 330 core

out vec4 FragColor;

in vec3 fragPosition;
in vec3 normal;

//in vec2 texCoord;
//
//uniform sampler2D texture_1;
//uniform sampler2D texture_2;

uniform vec3 objectColor;
uniform vec3 lightColor;
uniform vec3 lightPosition;
uniform vec3 viewPosition;

void main()
{
//    FragColor = mix(texture(texture_1, texCoord), texture(texture_2, texCoord), 0.2);

    vec3 norm = normalize(normal);
    vec3 lightDirection = normalize(lightPosition - fragPosition);

    float diff = max(dot(norm, lightDirection), 0.0);
    vec3 diffuse = diff * lightColor;

    float ambientStrength = 0.1f;
    vec3 ambient = ambientStrength * lightColor;

    float specularStrength = 0.5;

    vec3 viewDirection = normalize(viewPosition - fragPosition);
    vec3 reflectDirection = reflect(-lightDirection, norm);

    float spec = pow(max(dot(viewDirection, reflectDirection), 0.0), 32);
    vec3 specular = specularStrength * spec * lightColor;

    FragColor = vec4((ambient + diffuse + specular) * objectColor, 1.0);
}
