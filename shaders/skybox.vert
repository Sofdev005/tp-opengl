#version 330 core
layout(location=0) in vec3 aPos;
uniform mat4 view;
uniform mat4 projection;
out vec3 direction;
void main(){ direction=aPos; vec4 p=projection*view*vec4(aPos*450.0,1.0); gl_Position=p.xyww; }
