#version 330 core
in vec2 uv;
out vec4 FragColor;
uniform sampler2D scene;
uniform sampler2D bloomBlur;
uniform float bloomStrength;
uniform float exposure;
uniform bool dreamEnabled;
uniform float time;
void main(){
 vec2 sampleUV=uv;
 if(dreamEnabled){
  float wave=sin(uv.y*28.0+time*1.6)+0.45*sin(uv.y*61.0-time*1.1);
  sampleUV.x+=wave*0.0026;
  sampleUV.y+=cos(uv.x*21.0+time*0.8)*0.0018;
 }
 vec3 sceneColor=texture(scene,sampleUV).rgb;
 vec3 bloom=texture(bloomBlur,sampleUV).rgb;
 vec3 hdr=sceneColor+bloom*bloomStrength;
 if(dreamEnabled){
  float chroma=0.0025+0.0015*sin(time*1.3);
  float red=texture(scene,sampleUV+vec2(chroma,0.0)).r;
  float blue=texture(scene,sampleUV-vec2(chroma,0.0)).b;
  hdr.r=mix(hdr.r,red+bloom.r*bloomStrength,0.58);
  hdr.b=mix(hdr.b,blue+bloom.b*bloomStrength,0.58);
  float veil=0.5+0.5*sin(time*0.42+uv.y*7.0+uv.x*4.0);
  hdr*=mix(vec3(1.0),vec3(0.82,0.93,1.14),0.08+0.10*veil);
  float glitchBand=step(0.992,fract(uv.y*9.0+time*0.11))*0.035;
  hdr.rgb+=glitchBand*vec3(0.16,0.05,0.23);
 }
 vec3 mapped=vec3(1.0)-exp(-hdr*exposure);
 mapped=pow(mapped,vec3(1.0/2.2));
 FragColor=vec4(mapped,1.0);
}
