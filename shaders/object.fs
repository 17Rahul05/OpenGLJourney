#version 330 core
struct Material {
    sampler2D diffuse;  // Color of material surface under diffuse lighting (ambient same)
    sampler2D specular;      // Color of specular highlight on the surface
    float shininess;    // Scattering (radius) of the specular highlight
};

struct Light {
    vec3 position;// for directional light (like the Sun)

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;
};


in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
out vec4 FragColor;


uniform Material material;
uniform Light light;

uniform vec3 viewPos;

void main() {

    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(light.position - FragPos);
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    // vec3 lightDir = normalize(-light.direction);

    float diffuseStrength = max(dot(norm, lightDir), 0.0f);
    float specularStrength = pow(max(dot(viewDir, reflectDir), 0.0f), material.shininess);
    float dist = length(light.position - FragPos);
    float attenuation = 1.0f / (light.constant + light.linear * dist + light.quadratic * (dist * dist));

    vec3 ambient = vec3(texture(material.diffuse, TexCoords)) * light.ambient;
    vec3 diffuse = diffuseStrength * vec3(texture(material.diffuse, TexCoords)) * light.diffuse;
    vec3 specular = specularStrength * vec3(texture(material.specular, TexCoords)) * light.specular;

    ambient *= attenuation;
    diffuse *= attenuation;
    specular *= attenuation;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0f);
}