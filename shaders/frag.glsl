#version 330 core

//#define POINT_LIGHTS 4

out vec4 fragColor;

in vec3 fragPosition;
in vec3 normal;
in vec2 uv;

struct Material {
    sampler2D diffuse;
    sampler2D specular;
    float shininess;
};

struct DirectionalLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    vec3 position;
    float constant;
    float linear;
    float quadratic;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

uniform Material material;
uniform DirectionalLight directionalLight;
//uniform PointLight pointLights[POINT_LIGHTS];
uniform vec3 viewPosition;
uniform bool hasTexture;

vec3 objectColor = vec3(1.0, 1.0, 1.0);

vec3 CalcDirectionalLight(DirectionalLight light, vec3 normal, vec3 viewDirection);
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPosition, vec3 viewDirection);

void main()
{
    vec3 norm = normalize(normal);
    vec3 viewDirection = normalize(viewPosition - fragPosition);

    vec3 result = CalcDirectionalLight(directionalLight, norm, viewDirection);

    //for (int i = 0; i < POINT_LIGHTS; i++)
    //{
    //    result += CalcPointLight(pointLights[i], norm, fragPosition, viewDirection);
    //}

    fragColor = vec4(result, 1.0);
}

vec3 CalcDirectionalLight(DirectionalLight light, vec3 normal, vec3 viewDirection)
{
    vec3 lightDirection = normalize(-light.direction);

    vec3 halfwayDirection = normalize(lightDirection + viewDirection);
    float spec = pow(max(dot(normal, halfwayDirection), 0.0), material.shininess);

    float diff = max(dot(normal, lightDirection), 0.0);

    vec3 diffuseColor = objectColor;
    vec3 specularColor = vec3(1.0);

    if (hasTexture)
    {
        diffuseColor = vec3(texture(material.diffuse, uv));
        specularColor = vec3(texture(material.specular, uv));
    }

    vec3 ambient = light.ambient * diffuseColor;
    vec3 diffuse = light.diffuse * diff * diffuseColor;
    vec3 specular = light.specular * spec * specularColor;

    return ambient + diffuse + specular;
}

vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPosition, vec3 viewDirection)
{
    vec3 lightDirection = normalize(light.position - fragPosition);

    float diff = max(dot(normal, lightDirection), 0.0);

    vec3 reflectDirection = reflect(-lightDirection, normal);
    float spec = pow(max(dot(viewDirection, reflectDirection), 0.0), material.shininess);

    float distance = length(light.position - fragPosition);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));

    vec3 diffuseColor = objectColor;
    vec3 specularColor = vec3(1.0);

    if (hasTexture)
    {
        diffuseColor = vec3(texture(material.diffuse, uv));
        specularColor = vec3(texture(material.specular, uv));
    }

    vec3 ambient = light.ambient * diffuseColor;
    vec3 diffuse = light.diffuse * diff * diffuseColor;
    vec3 specular = light.specular * spec * specularColor;

    return ambient + (diffuse + specular) * attenuation;
}
