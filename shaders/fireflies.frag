#version 330 core
in float pulse;
layout(location=0) out vec4 FragColor;
layout(location=1) out vec4 BrightColor;
void main(){vec2 q=gl_PointCoord*2.0-1.0;float r=dot(q,q);if(r>1.0)discard;float glow=exp(-5.0*r);float core=exp(-25.0*r);float a=(glow*0.42+core*0.75)*pulse;vec3 color=vec3(3.8,1.9,0.62)*(glow*0.4+core*0.8)*pulse;FragColor=vec4(color,a);BrightColor=vec4(color,1.0);}
