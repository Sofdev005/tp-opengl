#pragma once
#include "Shader.h"
#include <glad/glad.h>
#include <iostream>

class BloomPipeline {
public:
    BloomPipeline() : blur("shaders/fullscreen.vert","shaders/bloom_blur.frag"),
                     composite("shaders/fullscreen.vert","shaders/bloom_composite.frag") {
        const float quad[] = {-1,-1,0,0, 1,-1,1,0, -1,1,0,1, 1,1,1,1};
        glGenVertexArrays(1,&quadVao); glGenBuffers(1,&quadVbo);
        glBindVertexArray(quadVao); glBindBuffer(GL_ARRAY_BUFFER,quadVbo);
        glBufferData(GL_ARRAY_BUFFER,sizeof(quad),quad,GL_STATIC_DRAW);
        glEnableVertexAttribArray(0); glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,4*sizeof(float),(void*)0);
        glEnableVertexAttribArray(1); glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,4*sizeof(float),(void*)(2*sizeof(float)));
        glBindVertexArray(0);
        blur.use(); blur.setInt("image",0);
        composite.use(); composite.setInt("scene",0); composite.setInt("bloomBlur",1);
    }
    ~BloomPipeline(){ destroyTargets(); if(quadVbo)glDeleteBuffers(1,&quadVbo); if(quadVao)glDeleteVertexArrays(1,&quadVao); }
    BloomPipeline(const BloomPipeline&)=delete; BloomPipeline& operator=(const BloomPipeline&)=delete;
    bool begin(int w,int h){
        if(!blur.valide()||!composite.valide()||w<=0||h<=0)return false;
        if(w!=width||h!=height)createTargets(w,h);
        if(!hdrFbo)return false;
        glBindFramebuffer(GL_FRAMEBUFFER,hdrFbo); glViewport(0,0,width,height);
        const float clear[4]={0,0,0,1};
        glClearBufferfv(GL_COLOR,0,clear); glClearBufferfv(GL_COLOR,1,clear); glClear(GL_DEPTH_BUFFER_BIT);
        return true;
    }
    void finish(int w,int h,bool dreamEnabled,float time){
        bool horizontal=true, first=true;
        blur.use();
        for(int i=0;i<8;++i){
            glBindFramebuffer(GL_FRAMEBUFFER,pingFbo[horizontal?1:0]);
            glViewport(0,0,bloomWidth,bloomHeight);
            blur.setBool("horizontal",horizontal);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D,first?brightTexture:pingTexture[horizontal?0:1]);
            drawQuad(); horizontal=!horizontal; if(first)first=false;
        }
        glBindFramebuffer(GL_FRAMEBUFFER,0); glViewport(0,0,w,h); glDisable(GL_DEPTH_TEST);
        composite.use(); glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,sceneTexture);
        glActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,pingTexture[horizontal?0:1]);
        composite.setFloat("bloomStrength",dreamEnabled?1.12f:0.78f); composite.setFloat("exposure",1.0f);
        composite.setBool("dreamEnabled",dreamEnabled); composite.setFloat("time",time);
        drawQuad(); glActiveTexture(GL_TEXTURE0); glEnable(GL_DEPTH_TEST);
    }
private:
    Shader blur,composite;
    unsigned int quadVao=0,quadVbo=0,hdrFbo=0,sceneTexture=0,brightTexture=0,depthRbo=0;
    unsigned int pingFbo[2]={0,0},pingTexture[2]={0,0}; int width=0,height=0,bloomWidth=1,bloomHeight=1;
    void destroyTargets(){
        if(hdrFbo)glDeleteFramebuffers(1,&hdrFbo); if(depthRbo)glDeleteRenderbuffers(1,&depthRbo);
        if(sceneTexture)glDeleteTextures(1,&sceneTexture);if(brightTexture)glDeleteTextures(1,&brightTexture);
        glDeleteFramebuffers(2,pingFbo);glDeleteTextures(2,pingTexture);
        hdrFbo=depthRbo=sceneTexture=brightTexture=0;pingFbo[0]=pingFbo[1]=0;pingTexture[0]=pingTexture[1]=0;
    }
    static void configureTexture(unsigned int texture,int w,int h,GLint format){
        glBindTexture(GL_TEXTURE_2D,texture);glTexImage2D(GL_TEXTURE_2D,0,format,w,h,0,GL_RGBA,GL_FLOAT,nullptr);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    }
    void createTargets(int w,int h){
        destroyTargets();width=w;height=h;
        glGenFramebuffers(1,&hdrFbo);glBindFramebuffer(GL_FRAMEBUFFER,hdrFbo);
        glGenTextures(1,&sceneTexture);configureTexture(sceneTexture,w,h,GL_RGBA16F);glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,sceneTexture,0);
        glGenTextures(1,&brightTexture);configureTexture(brightTexture,w,h,GL_RGBA16F);glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT1,GL_TEXTURE_2D,brightTexture,0);
        const GLenum attachments[2]={GL_COLOR_ATTACHMENT0,GL_COLOR_ATTACHMENT1};glDrawBuffers(2,attachments);
        glGenRenderbuffers(1,&depthRbo);glBindRenderbuffer(GL_RENDERBUFFER,depthRbo);glRenderbufferStorage(GL_RENDERBUFFER,GL_DEPTH_COMPONENT24,w,h);glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,depthRbo);
        if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE)std::cerr<<"Bloom HDR framebuffer incomplete."<<std::endl;
        bloomWidth=glm::max(1,w/2);bloomHeight=glm::max(1,h/2);
        glGenFramebuffers(2,pingFbo);glGenTextures(2,pingTexture);
        for(int i=0;i<2;++i){glBindFramebuffer(GL_FRAMEBUFFER,pingFbo[i]);configureTexture(pingTexture[i],bloomWidth,bloomHeight,GL_RGBA16F);glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,pingTexture[i],0);}
        glBindFramebuffer(GL_FRAMEBUFFER,0);
    }
    void drawQuad(){glBindVertexArray(quadVao);glDrawArrays(GL_TRIANGLE_STRIP,0,4);glBindVertexArray(0);}
};

