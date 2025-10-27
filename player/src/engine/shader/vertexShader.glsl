#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

uniform int videoFilter;

void main()
{
    gl_Position = vec4(aPos, 1.0);

    float x = aTexCoord.x;
    float y = 1.0 - aTexCoord.y;
    if (((videoFilter >> 1) & 1) == 1) {
        y = 1.0 - y;
    }
    TexCoord = vec2(x, y);
}