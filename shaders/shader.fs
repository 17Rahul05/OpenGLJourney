#version 330 core
out vec4 FragColor;

// in vec3 ourColor;
in vec2 TexCoord;

uniform sampler2D texture0;
uniform sampler2D texture1;
uniform float mixval;

void main() {
    vec4 brick = texture(texture0, TexCoord);
    vec4 luffy = texture(texture1, TexCoord);
    // vec4 luffy = texture(texture1, vec2(-TexCoord.s, TexCoord.t)); --> flipped luffy 
    FragColor = mix(brick, luffy, mixval);
}