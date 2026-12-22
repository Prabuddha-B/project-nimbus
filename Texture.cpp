#include <windows.h>
#include <glut.h>
#include <SOIL2.h>
#include <string>

#include "Texture.h"


// Apply Anisotropic Filtering to prevent MOIRE patterns on textures
#ifndef GL_TEXTURE_MAX_ANISOTROPY_EXT
#define GL_TEXTURE_MAX_ANISOTROPY_EXT 0x84FE
#endif
#ifndef GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT
#define GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT 0x84FF
#endif


GLuint grassTexture = 0;
GLuint sandTexture = 0;
GLuint metalTexture = 0;
GLuint woodTexture = 0;
GLuint bannerTexture = 0;
GLuint seatTexture = 0;
GLuint dirtTexture = 0;
GLuint castleTexture = 0;
GLuint daySkyTexture = 0;
GLuint nightSkyTexture = 0;
GLuint mountainTexture = 0;
GLuint treeTexture = 0;
GLuint carBodyTexture = 0;
GLuint carWindowTexture = 0;
GLuint carTireTexture = 0;

GLuint capeTexture = 0;
GLuint legsTexture = 0;
GLuint handsTexture = 0;
GLuint headTexture = 0;
GLuint bodyTexture = 0;
GLuint bristlesTexture = 0;

GLuint gryffindorTexture = 0;
GLuint gryffindorRoofTexture = 0;
GLuint gryffindorFlagTexture = 0;
GLuint gryffindorDeckTexture = 0;

GLuint slytherinTexture = 0;
GLuint slytherinRoofTexture = 0;
GLuint slytherinFlagTexture = 0;
GLuint slytherinDeckTexture = 0;

GLuint ravenclawTexture = 0;
GLuint ravenclawRoofTexture = 0;
GLuint ravenclawFlagTexture = 0;
GLuint ravenclawDeckTexture = 0;

GLuint hufflepuffTexture = 0;
GLuint hufflepuffRoofTexture = 0;
GLuint hufflepuffFlagTexture = 0;
GLuint hufflepuffDeckTexture = 0;

void loadTextures() {
    const auto* raw = reinterpret_cast<const char*>(glGetString(GL_EXTENSIONS));
    const std::string extensions = std::string(" ") + (raw ? raw : "") + " ";
    const auto hasExtension = [&extensions](const std::string& name) {
        return extensions.find(" " + name + " ") != std::string::npos;
    };

    // SOIL2 defaults to GL_CLAMP_TO_EDGE, which requires OpenGL 1.2 or an extension.
    const auto* version = reinterpret_cast<const char*>(glGetString(GL_VERSION));
    const bool legacy = !version || std::string(version).find("1.0") == 0 ||
                        std::string(version).find("1.1") == 0;
    unsigned int flags = SOIL_FLAG_MIPMAPS;
    if (legacy && !hasExtension("GL_EXT_texture_edge_clamp") &&
                  !hasExtension("GL_SGIS_texture_edge_clamp")) {
        flags |= SOIL_FLAG_TEXTURE_REPEATS;
    }
    const auto loadTexture = [flags](const char* path) {
        return SOIL_load_OGL_texture(path, SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, flags);
    };

    // -------------------- Grass ----------------------------------
    grassTexture = loadTexture("Textures/grass.jpg");
    glBindTexture(GL_TEXTURE_2D, grassTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    // -------------------- Tress ----------------------------------
    treeTexture = loadTexture("Textures/tree.png");
    glBindTexture(GL_TEXTURE_2D, treeTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    // -------------------- Sand ----------------------------------
    sandTexture = loadTexture("Textures/sand.jpg");
    glBindTexture(GL_TEXTURE_2D, sandTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    // -------------------- Metal ----------------------------------
    metalTexture = loadTexture("Textures/metal.jpg");
    glBindTexture(GL_TEXTURE_2D, metalTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    // -------------------- Wood ----------------------------------
    woodTexture = loadTexture("Textures/wood.jpg");
    glBindTexture(GL_TEXTURE_2D, woodTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    // -------------------- Banner ----------------------------------
    bannerTexture = loadTexture("Textures/banner.png");
    glBindTexture(GL_TEXTURE_2D, bannerTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    // -------------------- Seats ----------------------------------
    seatTexture = loadTexture("Textures/seats.jpg");
    glBindTexture(GL_TEXTURE_2D, seatTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    if (hasExtension("GL_EXT_texture_filter_anisotropic") ||
        hasExtension("GL_ARB_texture_filter_anisotropic")) {
        GLfloat maxAniso = 1.0f;
        glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &maxAniso);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, maxAniso);
    }

    glBindTexture(GL_TEXTURE_2D, 0);

    // -------------------- Dirt ----------------------------------
    dirtTexture = loadTexture("Textures/dirt.jpg");
    glBindTexture(GL_TEXTURE_2D, dirtTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    // -------------------- Mountain ----------------------------------
    mountainTexture = loadTexture("Textures/mountain.png");
    glBindTexture(GL_TEXTURE_2D, mountainTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);


    // -------------------- Gryffindor Tower  --------------------
    gryffindorTexture = loadTexture("Textures/gryffindorTower.png");
    glBindTexture(GL_TEXTURE_2D, gryffindorTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);


    // -------------------- Gryffindor Roof --------------------

    gryffindorRoofTexture = loadTexture("Textures/gryffindorRoof.png");
    glBindTexture(GL_TEXTURE_2D, gryffindorRoofTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);


    // -------------------- Gryffindor Flag --------------------

    gryffindorFlagTexture = loadTexture("Textures/gryffindorFlag.png");
    glBindTexture(GL_TEXTURE_2D, gryffindorFlagTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    // -------------------- Gryffindor Deck --------------------
    gryffindorDeckTexture = loadTexture("Textures/gryffindorDeck.png");
    glBindTexture(GL_TEXTURE_2D, gryffindorDeckTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    

    // -------------------- Slytherin Tower  --------------------
    slytherinTexture = loadTexture("Textures/slytherinTower.png");
    glBindTexture(GL_TEXTURE_2D, slytherinTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);


    // -------------------- Slytherin Roof --------------------

    slytherinRoofTexture = loadTexture("Textures/slytherinRoof.png");
    glBindTexture(GL_TEXTURE_2D, slytherinRoofTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);


    // -------------------- Slytherin Flag --------------------

    slytherinFlagTexture = loadTexture("Textures/slytherinFlag.png");
    glBindTexture(GL_TEXTURE_2D, slytherinFlagTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    // -------------------- Slytherin Deck --------------------
    slytherinDeckTexture = loadTexture("Textures/slytherinDeck.png");
    glBindTexture(GL_TEXTURE_2D, slytherinDeckTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);


    

    // -------------------- Ravenclaw Tower  --------------------
    ravenclawTexture = loadTexture("Textures/ravenclawTower.png");
    glBindTexture(GL_TEXTURE_2D, ravenclawTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);


    // -------------------- Ravenclaw Roof --------------------

    ravenclawRoofTexture = loadTexture("Textures/ravenclawRoof.png");
    glBindTexture(GL_TEXTURE_2D, ravenclawRoofTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);


    // -------------------- Ravenclaw Flag --------------------

    ravenclawFlagTexture = loadTexture("Textures/ravenclawFlag.png");
    glBindTexture(GL_TEXTURE_2D, ravenclawFlagTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    // -------------------- Ravenclaw Deck --------------------
    ravenclawDeckTexture = loadTexture("Textures/ravenclawDeck.png");
    glBindTexture(GL_TEXTURE_2D, ravenclawDeckTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);


   

    // -------------------- Hufflepuff Tower  --------------------
    hufflepuffTexture = loadTexture("Textures/hufflepuffTower.png");
    glBindTexture(GL_TEXTURE_2D, hufflepuffTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);


    // -------------------- Hufflepuff Roof --------------------

    hufflepuffRoofTexture = loadTexture("Textures/hufflepuffRoof.png");
    glBindTexture(GL_TEXTURE_2D, hufflepuffRoofTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);


    // -------------------- Hufflepuff Flag --------------------

    hufflepuffFlagTexture = loadTexture("Textures/hufflepuffFlag.png");
    glBindTexture(GL_TEXTURE_2D, hufflepuffFlagTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    // -------------------- Hufflepuff Deck --------------------
    hufflepuffDeckTexture = loadTexture("Textures/hufflepuffDeck.png");
    glBindTexture(GL_TEXTURE_2D, hufflepuffDeckTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);


	// -------------------- Castle Texture --------------------
    // Must use SOIL_LOAD_RGBA instead of AUTO to load the transparency channel
    castleTexture = SOIL_load_OGL_texture("Textures/castle.png", SOIL_LOAD_RGBA, SOIL_CREATE_NEW_ID, flags);
    glBindTexture(GL_TEXTURE_2D, castleTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP); 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

	// -------------------- Sky Textures --------------------
    daySkyTexture = loadTexture("Textures/daySky.jpg");
    glBindTexture(GL_TEXTURE_2D, daySkyTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP); 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    nightSkyTexture = loadTexture("Textures/nightSky.png");
    glBindTexture(GL_TEXTURE_2D, nightSkyTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, 0);

	// -------------------- Car Textures --------------------
    carBodyTexture = loadTexture("Textures/carBody.png");
    glBindTexture(GL_TEXTURE_2D, carBodyTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    carWindowTexture = loadTexture("Textures/carWindow.png");
    glBindTexture(GL_TEXTURE_2D, carWindowTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    carTireTexture = loadTexture("Textures/tire.png");
    glBindTexture(GL_TEXTURE_2D, carTireTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  
	// -------------------- Player Textures --------------------
    capeTexture = loadTexture("Textures/capeTexture.png");
    glBindTexture(GL_TEXTURE_2D, capeTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    legsTexture = loadTexture("Textures/legsTexture.png");
    glBindTexture(GL_TEXTURE_2D, legsTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    handsTexture = loadTexture("Textures/handsTexture.png");
    glBindTexture(GL_TEXTURE_2D, handsTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    headTexture = loadTexture("Textures/headTexture.png");
    glBindTexture(GL_TEXTURE_2D, headTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    bodyTexture = loadTexture("Textures/bodyTexture.png");
    glBindTexture(GL_TEXTURE_2D, bodyTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    bristlesTexture = loadTexture("Textures/bristlesTexture.jpg");
    glBindTexture(GL_TEXTURE_2D, bristlesTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}