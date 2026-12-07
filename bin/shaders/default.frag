#version 460

in vec2 texcoord;

out vec4 FragColor;

uniform sampler2D albedo;
uniform int useTexture = 1;          // 0 : on utilise baseColor (ex. le sol)
uniform vec3 baseColor = vec3(.8);

void main() {
    vec3 color = useTexture != 0 ? texture(albedo, texcoord).xyz : baseColor;

    FragColor = vec4(color, 1.0);
}
