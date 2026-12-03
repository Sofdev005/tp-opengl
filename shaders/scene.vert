#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aUV;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normalMatrix;
uniform bool waterSurface;
uniform float time;
out vec3 FragPos;
out vec3 Normal;
out vec2 UV;
out float viewDistance;
void main(){
 vec3 worldPos=(model*vec4(aPos,1.0)).xyz;
 vec3 worldNormal=normalize(normalMatrix*aNormal);
 if(waterSurface){
  vec2 p=worldPos.xz;
  float phase1=dot(p,normalize(vec2(0.86,0.50)))*0.34+time*0.62;
  float phase2=dot(p,normalize(vec2(-0.42,0.91)))*0.57-time*0.82+1.3;
  float phase3=dot(p,normalize(vec2(0.22,-0.98)))*0.96+time*1.28+2.1;
  float phase4=dot(p,normalize(vec2(0.94,-0.34)))*1.48-time*1.55+0.4;
  float h1=0.28*sin(phase1), h2=0.12*sin(phase2), h3=0.055*sin(phase3), h4=0.022*sin(phase4);
  worldPos.y+=h1+h2+h3+h4;
  // Gerstner-like horizontal travel keeps crests moving instead of pulsing in place.
  worldPos.xz+=normalize(vec2(0.86,0.50))*0.10*cos(phase1)
             +normalize(vec2(-0.42,0.91))*0.035*cos(phase2);
  float dx=0.28*0.34*0.86*cos(phase1)+0.12*0.57*(-0.42)*cos(phase2)
          +0.055*0.96*0.22*cos(phase3)+0.022*1.48*0.94*cos(phase4);
  float dz=0.28*0.34*0.50*cos(phase1)+0.12*0.57*0.91*cos(phase2)
          +0.055*0.96*(-0.98)*cos(phase3)+0.022*1.48*(-0.34)*cos(phase4);
  worldNormal=normalize(vec3(-dx,1.0,-dz));
 }
 FragPos=worldPos; Normal=worldNormal; UV=aUV;
 vec4 viewPos=view*vec4(worldPos,1.0);viewDistance=length(viewPos.xyz);
 gl_Position=projection*viewPos;
}
