#pragma once
#include "Mesh.h"
#include "Shader.h"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <vector>
#include <cmath>

class LighthouseBeam {
public:
 LighthouseBeam():mesh(makeCone()),shader("shaders/beam.vert","shaders/beam.frag"){}
 void draw(const glm::vec3& origin,const glm::vec3& direction,const glm::mat4& view,const glm::mat4& projection,bool enabled){
  if(!enabled||!shader.valide())return;
  glm::mat4 model(1.0f);model=glm::translate(model,origin);
  model*=glm::toMat4(glm::rotation(glm::vec3(0,0,-1),glm::normalize(direction)));
  model=glm::scale(model,glm::vec3(1.0f,1.0f,44.0f));
  shader.use();shader.setMat4("model",model);shader.setMat4("view",view);shader.setMat4("projection",projection);
  glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE);glDepthMask(GL_FALSE);glDisable(GL_CULL_FACE);
  mesh.dessiner();glEnable(GL_CULL_FACE);glDepthMask(GL_TRUE);glDisable(GL_BLEND);
 }
private:
 Mesh mesh;Shader shader;
 static Mesh makeCone(){std::vector<Vertex> v;const int n=48;const float pi=3.14159265f;
  for(int i=0;i<n;++i){float a=2*pi*i/n,b=2*pi*(i+1)/n;glm::vec3 p0(cosf(a)*0.24f,sinf(a)*0.24f,-1),p1(cosf(b)*0.24f,sinf(b)*0.24f,-1),tip(0,0,0);glm::vec3 normal=glm::normalize(glm::vec3(cosf((a+b)*0.5f),sinf((a+b)*0.5f),0.24f));
   v.push_back({tip,normal,{0,0}});v.push_back({p0,normal,{0,1}});v.push_back({p1,normal,{1,1}});}
  return Mesh(std::move(v));
 }
};



