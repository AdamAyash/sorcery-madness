#version 330 core

in vec2 oTextureCoordinates;
out vec4 oColor;

uniform sampler2D oTexture0;

void main()
{
    oColor = vec4(texture(oTexture0, oTextureCoordinates));
}