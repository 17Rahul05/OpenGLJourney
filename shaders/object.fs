#version 330 core
in vec3 FragPos;
in vec3 Normal;

out vec4 FragColor;

uniform vec3 objectColor;
uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 viewPos;

void main() {
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);

    float specularStrength = pow(max(dot(viewDir, reflectDir), 0.0f), 32);
    float diffuseStrength = max(dot(norm, lightDir), 0.0f);
    float ambientStrength = 0.1f;
    float specularIntensity = 0.5f;

    vec3 ambient = ambientStrength * lightColor;
    vec3 diffuse = diffuseStrength * lightColor;
    vec3 specular = specularIntensity * specularStrength * lightColor;

    vec3 result = (ambient + diffuse + specular) * objectColor;
    FragColor = vec4(result, 1.0f);
}