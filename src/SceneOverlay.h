#pragma once
#include "Shader.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <array>
#include <string>
#include <sstream>
#include <vector>
#include <cstdint>

class SceneOverlay {
    struct V { float x,y,r,g,b,a; };
public:
    SceneOverlay() : shader("shaders/ui.vert", "shaders/ui.frag") {
        glGenVertexArrays(1,&vao); glGenBuffers(1,&vbo);
        glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER,vbo);
        glEnableVertexAttribArray(0); glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(V),(void*)0);
        glEnableVertexAttribArray(1); glVertexAttribPointer(1,4,GL_FLOAT,GL_FALSE,sizeof(V),(void*)(2*sizeof(float)));
        glBindVertexArray(0);
    }
    ~SceneOverlay(){ if(vbo)glDeleteBuffers(1,&vbo); if(vao)glDeleteVertexArrays(1,&vao); }
    SceneOverlay(const SceneOverlay&)=delete; SceneOverlay& operator=(const SceneOverlay&)=delete;
    bool valide() const{return shader.valide();}
    void draw(int width,int height,int fps,bool spotlight,bool moon,bool fogEnabled,
              bool vsync,bool wireframe,
              bool dream,bool rain,bool ambience,bool dreamAudio,
              const std::array<float,3>& audioVolumes,int selectedAudio,float audioSaved,bool rainTrackReady) {
        if(width<=0||height<=0||!shader.valide())return;
        vertices.clear();
        rect(18,18,360,350,{0.025f,0.055f,0.105f,0.86f});
        rect(18,18,360,3,{0.26f,0.70f,0.92f,0.95f});
        text(34,34,"THE LAST LIGHTHOUSE",2,{0.86f,0.93f,1.0f,1.0f});
        rect(34,58,328,1,{0.28f,0.46f,0.61f,0.75f});
        text(34,70,"WASD  MOVE     MOUSE  LOOK",1,{0.70f,0.81f,0.91f,1});
        text(34,88,"SPACE / CTRL  UP / DOWN",1,{0.70f,0.81f,0.91f,1});
        text(34,106,"SHIFT  FAST   CAPS LOCK  CURSOR",1,{0.70f,0.81f,0.91f,1});
        text(34,124,"P  BEACON        L  COTTAGES",1,{0.96f,0.72f,0.40f,1});
        text(34,142,"M  MOONLIGHT      G  FOG",1,{0.70f,0.81f,0.91f,1});
        text(34,160,"+/-  FOG DENSITY   F  WIREFRAME",1,{0.70f,0.81f,0.91f,1});
        text(34,178,"V  VSYNC     TAB  HUD     ESC  QUIT",1,{0.70f,0.81f,0.91f,1});
        rect(34,204,8,8,spotlight?glm::vec4(0.98f,0.62f,0.25f,1):glm::vec4(0.3f,0.34f,0.4f,1));
        text(48,202,spotlight?"BEACON ON":"BEACON OFF",1,{0.86f,0.90f,0.95f,1});
        rect(145,204,8,8,moon?glm::vec4(0.59f,0.75f,1,1):glm::vec4(0.3f,0.34f,0.4f,1));
        text(159,202,moon?"MOON ON":"MOON OFF",1,{0.86f,0.90f,0.95f,1});
        rect(250,204,8,8,fogEnabled?glm::vec4(0.55f,0.82f,0.91f,1):glm::vec4(0.3f,0.34f,0.4f,1));
        text(264,202,fogEnabled?"FOG":"CLEAR",1,{0.86f,0.90f,0.95f,1});
        rect(300,204,8,8,vsync?glm::vec4(0.48f,0.80f,0.67f,1):glm::vec4(0.3f,0.34f,0.4f,1));
        text(314,202,vsync?"VSYNC":"UNLIM",1,{0.86f,0.90f,0.95f,1});
        rect(34,222,328,1,{0.28f,0.46f,0.61f,0.65f});
        text(34,232,dream?"X DREAM ON":"X DREAM OFF",1,
             dream?glm::vec4(0.82f,0.62f,1.0f,1):glm::vec4(0.70f,0.81f,0.91f,1));
        text(184,232,rain?"R RAIN ON":"R RAIN OFF",1,
             rain?glm::vec4(0.55f,0.82f,0.98f,1):glm::vec4(0.70f,0.81f,0.91f,1));
        text(280,232,wireframe?"F WIRE":"F SOLID",1,
             wireframe?glm::vec4(1.0f,0.68f,0.32f,1):glm::vec4(0.70f,0.81f,0.91f,1));
        text(34,250,ambience?"J WIND ON":"J WIND OFF",1,
             ambience?glm::vec4(0.55f,0.82f,0.72f,1):glm::vec4(0.70f,0.81f,0.91f,1));
        text(184,250,dreamAudio?"K DREAM SOUND":"K SOUND OFF",1,
             dreamAudio?glm::vec4(0.82f,0.62f,1.0f,1):glm::vec4(0.70f,0.81f,0.91f,1));
        std::ostringstream levels;
        levels << "1 WIND " << static_cast<int>(audioVolumes[0]*100.0f)
               << "  2 RAIN " << static_cast<int>(audioVolumes[1]*100.0f)
               << "  3 DREAM " << static_cast<int>(audioVolumes[2]*100.0f);
        text(34,268,levels.str(),1,{0.72f,0.83f,0.93f,1});
        static const char* channelNames[] = {"WIND", "RAIN", "DREAM"};
        text(34,286,std::string("SELECTED ")+channelNames[glm::clamp(selectedAudio,0,2)],1,
             {0.94f,0.77f,0.47f,1});
        text(34,304,"1/2/3 SELECT  Z LOWER C RAISE  0 SAVE",1,{0.70f,0.81f,0.91f,1});
        if(audioSaved>0.0f) text(306,304,"SAVED",1,{0.48f,0.95f,0.69f,1});
        else if(audioSaved<0.0f) text(306,304,"ERROR",1,{1.0f,0.42f,0.34f,1});
        const char* rainStatus = !rainTrackReady ? "ADD MP3 IN ASSETS/AUDIO" :
            (rain ? "RAIN MP3 LOOPING" : "RAIN MP3 READY");
        text(34,322,rainStatus,1,
             rainTrackReady?glm::vec4(0.48f,0.95f,0.69f,1):glm::vec4(0.98f,0.72f,0.42f,1));
        rect(width-120,18,102,38,{0.025f,0.055f,0.105f,0.82f});
        rect(width-120,18,3,38,{0.26f,0.70f,0.92f,0.95f});
        text(width-106,31,std::to_string(fps)+" FPS",2,{0.86f,0.94f,1.0f,1});

        shader.use(); shader.setVec2("screenSize",glm::vec2((float)width,(float)height));
        glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER,vbo);
        glBufferData(GL_ARRAY_BUFFER,(GLsizeiptr)(vertices.size()*sizeof(V)),vertices.data(),GL_DYNAMIC_DRAW);
        glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE); glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glDrawArrays(GL_TRIANGLES,0,(GLsizei)vertices.size());
        glDisable(GL_BLEND); glEnable(GL_DEPTH_TEST); glEnable(GL_CULL_FACE); glBindVertexArray(0);
    }
private:
    unsigned int vao=0,vbo=0; Shader shader; std::vector<V> vertices;
    void quad(float x,float y,float w,float h,glm::vec4 c){
        V a{x,y,c.r,c.g,c.b,c.a},b{x+w,y,c.r,c.g,c.b,c.a},d{x,y+h,c.r,c.g,c.b,c.a},e{x+w,y+h,c.r,c.g,c.b,c.a};
        vertices.insert(vertices.end(),{a,b,e,a,e,d});
    }
    void rect(float x,float y,float w,float h,glm::vec4 c){quad(x,y,w,h,c);}
    void text(float x,float y,const std::string& s,int scale,glm::vec4 c){
        float cursor=x;
        for(char ch:s){if(ch==' '){cursor+=4*scale;continue;}drawGlyph(cursor,y,ch,scale,c);cursor+=6*scale;}
    }
    void drawGlyph(float x,float y,char ch,int s,glm::vec4 c){
        // Compact 5x7 bitmap rows, each row uses its low five bits.
        static const uint8_t rows[36][7]={
          {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
          {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14}
        };
        int idx=ch>='A'&&ch<='Z'?ch-'A':(ch>='0'&&ch<='9'?26+ch-'0':-1);
        if(idx>=0){for(int r=0;r<7;++r)for(int col=0;col<5;++col)if(rows[idx][r]&(1u<<(4-col)))quad(x+col*s,y+r*s,s,s,c);}
        else if(ch=='/'||ch=='+'||ch=='-'||ch==':'){
            if(ch=='-')quad(x+1*s,y+3*s,3*s,s,c); if(ch=='+'){quad(x+2*s,y+1*s,s,5*s,c);quad(x,y+3*s,5*s,s,c);} if(ch=='/')for(int i=0;i<5;++i)quad(x+(4-i)*s,y+i*s,s,s,c);if(ch==':'){quad(x+2*s,y+1*s,s,s,c);quad(x+2*s,y+5*s,s,s,c);}
        }
    }
};



