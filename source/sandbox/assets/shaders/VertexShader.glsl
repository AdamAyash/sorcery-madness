#version 330 core

layout (location = 0) in vec2 oPosition;
layout (location = 1) in vec2 oTextureCoordinatesInput;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec2 oTextureCoordinates;

void main()
{
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(oPosition, 0.0, 1.0);
    oTextureCoordinates = oTextureCoordinatesInput;
}