#include <iostream>
#include "SDL3/SDL.h"

#include "GL/glew.h"
#include "GL/GL.h"
#include "SDL3/SDL_opengl.h"

#define BASE_WIDTH 640
#define BASE_HEIGHT 480

#define Matrix4x4 float[4][4];

SDL_Window* mainWindow;
SDL_Event evt;
SDL_GLContext glCtx;

int main(int, char**){
    if(!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr<<"Could not initialize SDL3:\t"<<SDL_GetError()<<std::endl;
        return EXIT_FAILURE;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    mainWindow = SDL_CreateWindow("Main Window", BASE_WIDTH, BASE_HEIGHT, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if(mainWindow == NULL) {
        std::cerr<<"Could not open window:\t"<<SDL_GetError()<<std::endl;
        return EXIT_FAILURE;
    }

    glCtx = SDL_GL_CreateContext(mainWindow);

    GLenum initGLEW = glewInit();
    if(initGLEW!=GLEW_OK) {
        std::cerr<<"Could not initialize GLEW:\t"<<glewGetErrorString(initGLEW)<<std::endl;
        return EXIT_FAILURE;
    }
    glewExperimental = true;


    SDL_ShowWindow(mainWindow);

    bool run = true;
    while(run) {
        SDL_PollEvent(&evt); 
        switch(evt.type) {
                case SDL_EVENT_QUIT:
                    run = false;
                    break;
        }

        SDL_GL_SwapWindow(mainWindow);

        glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
    }
    SDL_DestroyWindow(mainWindow);
    SDL_Quit();
}
