#version 330 core
out vec4 FragColor;
in vec2 texCoord;

uniform sampler2D uTexture;

void main() {
//    FragColor = vec4(texCoord, 0.0, 1.0);
    FragColor = texture(uTexture, texCoord);
}
