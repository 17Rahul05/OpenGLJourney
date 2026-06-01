#version 330 core
in vec3 FragPos;
in vec3 Normal;
out vec4 FragColor;

struct Material {
    vec3 ambient;       // Color material surface reflects under ambient lighting
    vec3 diffuse;       // Color of material surface under diffuse lighting
    vec3 specular;      // Color of specular highlight on the surface
    float shininess;    // Scattering (radius) of the specular highlight
};

struct Light {
    vec3 lightPos;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

uniform Material material;
uniform Light light;

uniform vec3 viewPos;

void main() {
    // ambient
    vec3 ambient = material.ambient * light.ambient;

    // diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(light.lightPos - FragPos);
    float diffuseStrength = max(dot(norm, lightDir), 0.0f);
    vec3 diffuse = (diffuseStrength * material.diffuse)  * light.diffuse;

    // specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float specularStrength = pow(max(dot(viewDir, reflectDir), 0.0f), material.shininess);
    vec3 specular = (specularStrength * material.specular) * light.specular;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0f);
}