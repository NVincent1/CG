#version 400

uniform mat4 projMat, viewMat, modelMat;

in vec3 vPosition;
in vec4 vColor;
in vec3 vNormal;
out vec4 color;

void main()
{
    gl_Position = projMat*viewMat*modelMat*vec4(vPosition, 1);
    color = vColor;
}
