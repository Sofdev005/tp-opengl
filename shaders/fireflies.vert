#version 330 core
layout(location=0) in vec3 aPosition;
layout(location=1) in float aSeed;
uniform mat4 view;
uniform mat4 projection;
uniform float time;
uniform vec3 emitterOffset;
out float pulse;
void main(){vec3 p=aPosition+emitterOffset;p.y+=0.18*sin(time*1.7+aSeed);p.x+=0.12*sin(time*0.9+aSeed*1.7);vec4 v=view*vec4(p,1.0);gl_Position=projection*v;gl_PointSize=clamp(150.0/max(-v.z,2.0),5.0,15.0);pulse=0.45+0.55*sin(time*2.2+aSeed);}
