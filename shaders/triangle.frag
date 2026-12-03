#version 330 core
in vec3 couleurSommet;

uniform float u_time; // Variable uniforme pour l'animation

out vec4 FragColor;

void main()
{
    vec3 animatedColor = couleurSommet * (0.8f + 0.2f * sin(u_time * 3.0f));
    FragColor = vec4(animatedColor, 1.0);
}