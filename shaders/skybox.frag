#version 330 core
in vec3 direction;
layout(location=0) out vec4 FragColor;
layout(location=1) out vec4 BrightColor;
uniform float time;
float hash21(vec2 p){ return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5453); }
void main(){
 vec3 d=normalize(direction);
 float horizon=clamp(d.y*0.5+0.5,0.0,1.0);
 vec3 col=mix(vec3(0.012,0.025,0.075),vec3(0.035,0.075,0.16),pow(horizon,0.7));
 float neb=max(0.0,1.0-abs(d.y-0.28)*3.5)*max(0.0,1.0-abs(d.x+0.25)*1.1);
 col+=neb*vec3(0.025,0.035,0.075);
 vec2 cell=vec2(atan(d.z,d.x)*115.0,asin(clamp(d.y,-1.0,1.0))*75.0);
 vec2 id=floor(cell), f=fract(cell)-0.5;
 float rnd=hash21(id);
 float star=1.0-smoothstep(0.025,0.11,length(f-(vec2(hash21(id+4.7),hash21(id+9.2))-0.5)*0.65));
 star*=step(0.965,rnd);
 float twinkle=0.72+0.28*sin(time*(1.4+rnd*2.0)+rnd*30.0);
 col+=star*twinkle*mix(vec3(0.45,0.62,1.0),vec3(1.0,0.83,0.62),hash21(id+2.3))*1.7;
 // Subtle moon glow high in the sky.
 float moon=pow(max(dot(d,normalize(vec3(-0.55,0.63,-0.54))),0.0),180.0);
 col+=moon*vec3(0.9,0.83,0.64)*1.6;
 FragColor=vec4(col,1.0);
 vec3 starColor=star*twinkle*mix(vec3(0.45,0.62,1.0),vec3(1.0,0.83,0.62),hash21(id+2.3))*1.7;
 BrightColor=dot(starColor,vec3(0.2126,0.7152,0.0722))>1.0?vec4(starColor,1.0):vec4(0.0,0.0,0.0,1.0);
}

