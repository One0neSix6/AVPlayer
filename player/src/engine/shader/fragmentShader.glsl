#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D texture1;
uniform int videoFilter;

void main()
{
    FragColor = texture(texture1, TexCoord);
    // 反转色相
    if (((videoFilter >> 2) & 1) == 1) {
        FragColor = vec4(vec3(dot(FragColor.rgb, vec3(0.299f, 0.587f, 0.114f))), FragColor.a);
    }
    // 灰度
    if (((videoFilter >> 3) & 1) == 1) {
        FragColor = vec4(1.0f - FragColor.rgb, FragColor.a);
    }
}