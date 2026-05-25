void drawRoomInterior() {
    float w = 100.0f, d = 60.0f, h = 10.0f;
    float cx = -80.0f, cz = 5.0f;

    // Floor – dark polished wood/planks look
    glPushMatrix();
    glColor3f(0.18f, 0.10f, 0.22f);  // deep purple brown
    glTranslatef(cx, 0.0f, cz);
    glScalef(w, 0.2f, d);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Ceiling – darker matte tone for contrast
    glPushMatrix();
    glColor3f(0.12f, 0.08f, 0.15f);  // dark indigo
    glTranslatef(cx, h, cz);
    glScalef(w, 0.2f, d);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Left wall – cool violet
    glPushMatrix();
    glColor3f(0.25f, 0.13f, 0.35f);  // rich violet
    glTranslatef(cx - w / 2.0f, h / 2.0f, cz);
    glScalef(0.2f, h, d);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Right wall – slightly different tone
    glPushMatrix();
    glColor3f(0.27f, 0.14f, 0.38f);  // deeper violet
    glTranslatef(cx + w / 2.0f, h / 2.0f, cz);
    glScalef(0.2f, h, d);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Back wall – dramatic dark purple-gray
    glPushMatrix();
    glColor3f(0.22f, 0.12f, 0.28f);  // muted purple
    glTranslatef(cx, h / 2.0f, cz - d / 2.0f);
    glScalef(w, h, 0.2f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Front wall with door gap
    float doorWidth = 10.0f;
    float doorHeight = 7.0f;

    // Left of door
    glPushMatrix();
    glColor3f(0.23f, 0.13f, 0.33f);  // blended with left/right walls
    glTranslatef(cx - (w / 4.0f), h / 2.0f, cz + d / 2.0f);
    glScalef((w - doorWidth) / 2.0f, h, 0.2f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Right of door
    glPushMatrix();
    glColor3f(0.23f, 0.13f, 0.33f);
    glTranslatef(cx + (w / 4.0f), h / 2.0f, cz + d / 2.0f);
    glScalef((w - doorWidth) / 2.0f, h, 0.2f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Top of door
    glPushMatrix();
    glColor3f(0.23f, 0.13f, 0.33f);
    glTranslatef(cx, h - ((h - doorHeight) / 2.0f), cz + d / 2.0f);
    glScalef(doorWidth, h - doorHeight, 0.2f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Ceiling light cube (soft glow)
    glPushMatrix();
    glColor3f(0.95f, 0.85f, 0.5f);  // warm yellow light
    glTranslatef(cx, h - 0.4f, cz);
    glutSolidCube(1.0f);
    glPopMatrix();
}
