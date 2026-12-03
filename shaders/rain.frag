#version 330 core
in float fade;
layout(location=0) out vec4 FragColor;
layout(location=1) out vec4 BrightColor;
void main(){
 vec2 p=gl_PointCoord-vec2(0.5);
 float streak=exp(-p.x*p.x*55.0)*(1.0-smoothstep(0.18,0.5,abs(p.y)));
 float alpha=streak*fade*0.62;
 if(alpha<0.025) discard;
 vec3 rainColor=vec3(0.62,0.79,0.94);
 FragColor=vec4(rainColor,alpha);
 BrightColor=vec4(0.0,0.0,0.0,1.0);
}
