#version 330 core
struct Material {
    sampler2D texture_diffuse1;  // Color of material surface under diffuse lighting (ambient same)
    sampler2D texture_specular1; // Color of specular highlight on the surface
    float shininess;    // Scattering (radius) of the specular highlight
};

struct DirLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;
};

struct SpotLight {
    vec3 position;
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float cutoff;
    float outerCutoff;
    float constant;
    float linear;
    float quadratic;
    bool isOn;
};

#define NR_POINT_LIGHTS 0

vec3 CalcDirLight (DirLight light, vec3 normal, vec3 viewDir, vec3 difftexel, vec3 spectexel);
vec3 CalcPointLight (PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 difftexel, vec3 spectexel);
vec3 CalcSpotLight (SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 difftexel, vec3 spectexel);

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
out vec4 FragColor;


uniform Material material;
uniform DirLight dirLight;
#if NR_POINT_LIGHTS > 0
uniform PointLight pointLights[NR_POINT_LIGHTS];
#endif
uniform SpotLight spotLight;

uniform vec3 viewPos;

void main() {

    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 difftexel = vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 spectexel = vec3(texture(material.texture_specular1, TexCoords));

    vec3 Color = CalcDirLight(dirLight, norm, viewDir, difftexel, spectexel);
#if NR_POINT_LIGHTS > 0
    for (int i = 0; i < NR_POINT_LIGHTS; i++) {
        Color += CalcPointLight(pointLights[i], norm, FragPos, viewDir, difftexel, spectexel);
    }
#endif
    Color += CalcSpotLight(spotLight, norm, FragPos, viewDir, difftexel, spectexel);

    FragColor = vec4(Color, 1.0f);
}




vec3 CalcDirLight (DirLight light, vec3 normal, vec3 viewDir, vec3 difftexel, vec3 spectexel) {
    vec3 lightDir = normalize(-light.direction);
    vec3 reflectDir = reflect(-lightDir, normal);

    float diffuseIntensity = max(dot(lightDir, normal), 0.0f);
    float specularIntensity = pow(max(dot(viewDir, reflectDir), 0.0f), material.shininess);

    vec3 ambient = light.ambient * difftexel;
    vec3 diffuse = light.diffuse * difftexel * diffuseIntensity;
    vec3 specular = light.specular * spectexel * specularIntensity;

    return (ambient + diffuse + specular);
}

vec3 CalcPointLight (PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 difftexel, vec3 spectexel) {
    vec3 lightDir = normalize(light.position - fragPos);
    vec3 reflectDir = reflect(-lightDir, normal);

    float diffuseIntensity = max(dot(lightDir, normal), 0.0f);
    float specularIntensity = pow(max(dot(viewDir, reflectDir), 0.0f), material.shininess);

    float dist = length(light.position - fragPos);
    float attenuation = 1.0f / (light.constant + light.linear * dist + light.quadratic * (dist * dist));

    vec3 ambient = light.ambient * difftexel * attenuation;
    vec3 diffuse = light.diffuse * difftexel * attenuation * diffuseIntensity;
    vec3 specular = light.specular * spectexel * attenuation * specularIntensity;

    return (ambient + diffuse + specular);
}

vec3 CalcSpotLight (SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 difftexel, vec3 spectexel) {
    if (!light.isOn) return vec3(0.0f);
    vec3 lightDir = normalize(light.position - fragPos);
    vec3 reflectDir = reflect(-lightDir, normal);

    float diffuseIntensity = max(dot(lightDir, normal), 0.0f);
    float specularIntensity = pow(max(dot(viewDir, reflectDir), 0.0f), material.shininess);

    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.cutoff - light.outerCutoff;
    float intensity = clamp((theta - light.outerCutoff) / epsilon, 0.0f, 1.0f);
    float dist = length(light.position - fragPos);
    float attenuation = 1.0f / (light.constant + light.linear * dist + light.quadratic * (dist * dist));

    vec3 ambient = light.ambient * difftexel * attenuation;
    vec3 diffuse = light.diffuse * difftexel * intensity * attenuation * diffuseIntensity;
    vec3 specular = light.specular * spectexel * intensity * attenuation * specularIntensity;

    return (ambient + diffuse + specular);
}