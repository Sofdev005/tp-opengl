#version 330 core
in vec2 uv;
layout(location=0) out vec4 FragColor;
layout(location=1) out vec4 BrightColor;
void main(){float along=1.0-uv.y;float alpha=0.16*pow(along,0.82);float rib=0.93+0.07*sin(uv.x*130.0);vec3 beam=vec3(3.6,2.35,1.15)*rib;FragColor=vec4(beam,alpha);BrightColor=vec4(vec3(10.0,5.7,2.5)*rib,alpha);}
