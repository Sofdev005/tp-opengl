#pragma once
#include "Shader.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <cmath>
#include <fstream>
#include <cstddef>

class HouseFireflies {
    struct Particle { glm::vec3 position; float seed; };
public:
    explicit HouseFireflies(const std::vector<glm::vec3>& houseOrigins)
        : shader("shaders/fireflies.vert","shaders/fireflies.frag") {
        std::ifstream saved("assets/firefly_offset.txt");
        if(saved) saved>>emitterOffset.x>>emitterOffset.y>>emitterOffset.z;
        std::vector<Particle> p;
        unsigned int s=731;
        auto rnd=[&](){s=1664525u*s+1013904223u;return (s&0x00ffffffu)/16777215.0f;};
        for(const glm::vec3& origin:houseOrigins) {
            for(int i=0;i<18;++i) {
                float a=rnd()*6.2831853f, r=0.32f+rnd()*0.78f;
                p.push_back({origin+glm::vec3(cosf(a)*r,0.15f+rnd()*1.8f,sinf(a)*r),rnd()*60.0f});
            }
        }
        count=(GLsizei)p.size();
        glGenVertexArrays(1,&vao);glGenBuffers(1,&vbo);glBindVertexArray(vao);glBindBuffer(GL_ARRAY_BUFFER,vbo);
        glBufferData(GL_ARRAY_BUFFER,(GLsizeiptr)(p.size()*sizeof(Particle)),p.data(),GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Particle),(void*)0);
        glEnableVertexAttribArray(1);glVertexAttribPointer(1,1,GL_FLOAT,GL_FALSE,sizeof(Particle),(void*)offsetof(Particle,seed));glBindVertexArray(0);
    }
    ~HouseFireflies(){if(vbo)glDeleteBuffers(1,&vbo);if(vao)glDeleteVertexArrays(1,&vao);}
    HouseFireflies(const HouseFireflies&)=delete;HouseFireflies& operator=(const HouseFireflies&)=delete;
    void moveOffset(const glm::vec3& d){emitterOffset+=d;}
    glm::vec3 offset()const{return emitterOffset;}
    bool saveOffset()const{
        std::ofstream f("assets/firefly_offset.txt",std::ios::trunc);if(!f)return false;
        f<<emitterOffset.x<<' '<<emitterOffset.y<<' '<<emitterOffset.z<<'\n';return f.good();
    }
    void draw(const glm::mat4& view,const glm::mat4& projection,float time){
        shader.use();shader.setMat4("view",view);shader.setMat4("projection",projection);shader.setFloat("time",time);shader.setVec3("emitterOffset",emitterOffset);
        glEnable(GL_PROGRAM_POINT_SIZE);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE);
        glDepthMask(GL_FALSE);glBindVertexArray(vao);glDrawArrays(GL_POINTS,0,count);glBindVertexArray(0);
        glDepthMask(GL_TRUE);glDisable(GL_BLEND);glDisable(GL_PROGRAM_POINT_SIZE);
    }
private:
    unsigned int vao=0,vbo=0;GLsizei count=0;Shader shader;glm::vec3 emitterOffset{0.0f};
};
