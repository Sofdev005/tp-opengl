#version 330 core
layout(location=0) in vec3 aPosition;
layout(location=1) in float aSeed;
uniform mat4 view;
uniform mat4 projection;
uniform float time;
uniform vec3 cameraPos;
out float fade;
void main(){
 float fall=mod(aPosition.y-time*(17.0+mod(aSeed,5.0)),34.0)-17.0;
 vec3 p=cameraPos+aPosition;
 p.y=cameraPos.y+fall;
 p.x+=sin(time*0.48+aSeed)*0.72;
 p.z+=cos(time*0.32+aSeed*1.7)*0.42;
 vec4 viewPos=view*vec4(p,1.0);
 gl_Position=projection*viewPos;
 gl_PointSize=clamp(165.0/max(-viewPos.z,2.0),4.0,13.0);
 fade=clamp(1.0-(-viewPos.z)/110.0,0.32,1.0);
}
