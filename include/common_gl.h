#ifndef COMMON_GL_H
#define COMMON_GL_H

#ifdef __APPLE__
    #include <GLUT/glut.h>
    #include <OpenGL/gl.h>
    #include <OpenGL/glu.h>
#else
    #include <GL/glew.h>
    #include <GL/glut.h>
#endif

#endif
