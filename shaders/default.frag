#version 330 core
out vec4 FragColor;
in vec3 color;
in vec2 TexCoord;
varying lowp vec3 texColor;
uniform sampler2D uTexture;
uniform lowp float mix_amount = 0.5f;
void main()
{
    lowp vec4 texColor = texture2D(uTexture, TexCoord);
    
    FragColor = mix(texColor, vec4(color, 1), mix_amount);
}