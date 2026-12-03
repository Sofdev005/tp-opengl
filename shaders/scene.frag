#version 330 core
in vec3 FragPos;
in vec3 Normal;
in vec2 UV;
in float viewDistance;
layout(location=0) out vec4 FragColor;
layout(location=1) out vec4 BrightColor;
uniform vec3 objectColor;
uniform vec3 objectSpecular;
uniform float shininess;
uniform bool objectEmissive;
uniform bool waterSurface;
uniform float time;
uniform vec3 dirLightDirection;
uniform vec3 dirLightColor;
uniform float dirLightIntensity;
uniform bool dirLightActive;
uniform vec3 pointLightPos[6];
uniform vec3 pointLightColor;
uniform float pointLightIntensity;
uniform float pointLightRange;
uniform bool pointLightActive;
uniform vec3 spotlightPos;
uniform vec3 spotlightDir;
uniform vec3 spotlightColor;
uniform float spotlightIntensity;
uniform float spotlightCutoff;
uniform float spotlightOuterCutoff;
uniform float spotlightRange;
uniform bool spotlightActive;
uniform vec3 cameraPos;
uniform bool fogEnabled;
uniform float fogDensity;
uniform float fogNear;
uniform float fogFar;
uniform vec3 fogColor;
vec3 illuminate(vec3 base, vec3 spec, float gloss, vec3 n, float water){
 vec3 v=normalize(cameraPos-FragPos); vec3 c=base*(water>0.5?0.24:0.30);
 if(dirLightActive){vec3 l=normalize(dirLightDirection);float d=max(dot(n,l),0.0);c+=base*dirLightColor*d*dirLightIntensity*0.85;c+=spec*dirLightColor*pow(max(dot(v,reflect(-l,n)),0.0),gloss)*dirLightIntensity*0.35;}
 if(pointLightActive){for(int i=0;i<6;++i){vec3 delta=pointLightPos[i]-FragPos;float dist=length(delta);vec3 l=delta/max(dist,0.001);float a=1.0/(1.0+0.12*dist+0.035*dist*dist);a*=1.0-smoothstep(pointLightRange*0.75,pointLightRange,dist);c+=base*pointLightColor*max(dot(n,l),0.0)*pointLightIntensity*a*0.9;}}
 if(spotlightActive){vec3 delta=spotlightPos-FragPos;float dist=length(delta);vec3 l=delta/max(dist,0.001);float cone=dot(normalize(spotlightDir),-l);float inner=cos(spotlightCutoff),outer=cos(spotlightOuterCutoff);float beam=smoothstep(outer,inner,cone)*(1.0-smoothstep(spotlightRange*0.72,spotlightRange,dist));float a=1.0/(1.0+0.025*dist+0.002*dist*dist);c+=base*spotlightColor*max(dot(n,l),0.0)*spotlightIntensity*beam*a*2.8;}
 return c;
}
void main(){
 vec3 n=normalize(Normal); vec3 base=objectColor;
 if(waterSurface){
  vec2 p=FragPos.xz;
  float ripple=sin(p.x*0.78+p.y*0.38+time*0.52+sin(p.y*0.31-time*0.43)*0.55);
  float slope=length(n.xz);
  float crest=smoothstep(0.035,0.17,slope);
  base=mix(vec3(0.012,0.050,0.095),vec3(0.055,0.19,0.28),0.18+crest*0.34+(ripple*0.5+0.5)*0.10);
  float fresnel=pow(1.0-max(dot(n,normalize(cameraPos-FragPos)),0.0),3.0);
  vec3 water=illuminate(base,vec3(0.92,0.98,1.0),180.0,n,1.0);
  water=mix(water,vec3(0.12,0.30,0.43),fresnel*0.54);
  float glint=pow(max(dot(reflect(-normalize(dirLightDirection),n),normalize(cameraPos-FragPos)),0.0),120.0);
  if(dirLightActive) water+=glint*vec3(0.8,0.9,1.0)*0.9;
  water+=crest*vec3(0.025,0.055,0.075);
  // Marine haze grows with distance and gently merges the sea into the night horizon.
  float exponentialHaze=1.0-exp(-viewDistance*fogDensity*0.55);
  float horizonHaze=smoothstep(fogNear, fogFar, viewDistance)*0.35;
  float haze=clamp(max(exponentialHaze,horizonHaze),0.0,0.94);
  vec3 seaFogColor=mix(fogColor,vec3(0.10,0.17,0.27),0.72);
  if(fogEnabled) water=mix(water,seaFogColor,haze);
  FragColor=vec4(water,1.0);
  float brightness=dot(water,vec3(0.2126,0.7152,0.0722));
  BrightColor=brightness>1.0?vec4(water,1.0):vec4(0.0,0.0,0.0,1.0);
  return;
 }
 if(objectEmissive){vec3 glow=base*4.0;FragColor=vec4(glow,1.0);BrightColor=vec4(glow,1.0);return;}
 vec3 color=illuminate(base,objectSpecular,shininess,n,0.0);
 float heightFalloff=mix(1.0,0.45,smoothstep(0.0,14.0,max(FragPos.y,0.0)));
 float transmittance=exp(-fogDensity*viewDistance*0.55*heightFalloff);
 float fog=1.0-transmittance;
 fog=max(fog,smoothstep(fogNear,fogFar,viewDistance)*0.35);
 if(fogEnabled) color=mix(color,fogColor,clamp(fog,0.0,0.88));
 FragColor=vec4(color,1.0);
 float brightness=dot(color,vec3(0.2126,0.7152,0.0722));
 BrightColor=brightness>1.0?vec4(color,1.0):vec4(0.0,0.0,0.0,1.0);
}
