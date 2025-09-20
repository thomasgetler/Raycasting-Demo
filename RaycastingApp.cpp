#include "RaycastingApp.h"
#include <GLFW/glfw3.h>
#include <vector>
#include <iostream>
#include <cmath>
#include "structs.h"

#define PI 3.1415926535


class RaycastingApp {
public:
    //Starting Player location and player angle 
    float px = 300, py = 300;
    float pa = 0;
    float pdx = std::cos(pa) * 5;
    float pdy = std::sin(pa) * 5;

    std::vector<sqaureData> squareTracker;
    std::vector<sqaureData> redTracker;

    GLFWwindow* window = nullptr;

    void run() {
        if (!glfwInit()) return;

        window = glfwCreateWindow(1024, 512, "RayCasted", NULL, NULL);
        if (!window) {
            glfwTerminate();
            return;
        }

        glfwMakeContextCurrent(window);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, 1024, 0, 512, -1, 1);
        glMatrixMode(GL_MODELVIEW);

        glfwSetWindowUserPointer(window, this);
        glfwSetKeyCallback(window, key_callback_dispatch);
        glfwSetMouseButtonCallback(window, mouse_callback_dispatch);

        generateGrid();
        //gameloop
        while (!glfwWindowShouldClose(window)) {
            glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            drawGrid();
            drawCharacter();
            render3DView();

            glfwSwapBuffers(window);
            glfwPollEvents();
        }

        glfwTerminate();
    }

private:
    void drawCharacter() {
        glColor3f(1, 1, 0);
        glPointSize(8);
        glBegin(GL_POINTS);
        glVertex2i(px, py);
        glEnd();

        glLineWidth(6);
        glBegin(GL_LINES);
        glVertex2i(px, py);
        glVertex2i(px + pdx * 5, py + pdy * 5);
        glEnd();
    }

    void drawGrid() {
        //draws the grid 1 sqaure at a time via two triangles 
        for (const auto& square : squareTracker) {
            glColor3f(square.r, square.g, square.b);
            glBegin(GL_TRIANGLES);
            glVertex2i(square.smallestX, square.smallestY);
            glVertex2i(square.biggestX, square.smallestY);
            glVertex2i(square.biggestX, square.biggestY);

            glVertex2i(square.smallestX, square.smallestY);
            glVertex2i(square.smallestX, square.biggestY);
            glVertex2i(square.biggestX, square.biggestY);
            glEnd();
        }
    }
    //adds grid sqaures to square tracker
    void generateGrid() {
        const int gridSize = 6;
        const int cellSize = 60;

        for (int x = 0; x < gridSize; ++x) {
            for (int y = 0; y < gridSize; ++y) {
                int xo = x * cellSize;
                int yo = y * cellSize;

                int smallestX = xo + 1;
                int biggestX = xo + cellSize - 1;
                int smallestY = yo + 1;
                int biggestY = yo + cellSize - 1;

                squareTracker.emplace_back(smallestX, biggestX, smallestY, biggestY);
            }
        }
    }
    // casting rays to detect collsion based on ray length draw the wall height 
    void render3DView() {
        int numRays = 60;
        float fov = 60 * (PI / 180.0f);
        float rayAngle = pa - (fov / 2);

        for (int ray = 0; ray < numRays; ray++) {
            if (rayAngle < 0) rayAngle += 2 * PI;
            if (rayAngle > 2 * PI) rayAngle -= 2 * PI;

            float distanceToWall = 0.0f;
            float stepSize = 1.0f;
            float hitX = px;
            float hitY = py;
            bool hit = false;

            while (!hit && distanceToWall < 500.0f) {
                hitX += cos(rayAngle) * stepSize;
                hitY += sin(rayAngle) * stepSize;
                distanceToWall += stepSize;

                for (const auto& square : redTracker) {
                    if (hitX >= square.smallestX && hitX <= square.biggestX &&
                        hitY >= square.smallestY && hitY <= square.biggestY) {
                        hit = true;
                        break;
                    }
                }
            }

            float correctedDistance = distanceToWall * cos(rayAngle - pa);
            float lineHeight = (60 * 250) / correctedDistance;
            if (lineHeight > 512) lineHeight = 512;

            float lineStart = (512 / 2) - (lineHeight / 2);
            float lineEnd = (512 / 2) + (lineHeight / 2);

            float x = 512 + (ray * (512.0f / numRays));
            // draws the walls 
            glColor3f(1.0f - (correctedDistance / 500.0f), 0.0f - (correctedDistance / 500.0f), 0.0f);
            glBegin(GL_LINES);
            glVertex2f(x, lineStart);
            glVertex2f(x, lineEnd);
            glEnd();

            rayAngle += fov / float(numRays);
        }
    }
    //player movement 
    void key_callback(int key, int action) {
        if (action == GLFW_PRESS || action == GLFW_REPEAT) {
            if (key == GLFW_KEY_W) {
                px += pdx;
                py += pdy;
            }
            if (key == GLFW_KEY_S) {
                px -= pdx;
                py -= pdy;
            }
            if (key == GLFW_KEY_D) {
                pa += 0.1;
                if (pa > 2 * PI) pa = 0;
                pdx = std::cos(pa) * 5;
                pdy = std::sin(pa) * 5;
            }
            if (key == GLFW_KEY_A) {
                pa -= 0.1;
                if (pa < 0) pa = 2 * PI;
                pdx = std::cos(pa) * 5;
                pdy = std::sin(pa) * 5;
            }
        }
    }
    //allows the user to change the sqaures colors and create the custom levels 
    void mouse_callback(int button, int action) {
        if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
            double xMousePos, yMousePos;
            glfwGetCursorPos(window, &xMousePos, &yMousePos);
            int windowHeight = 512;
            yMousePos = windowHeight - yMousePos;

            for (auto& square : squareTracker) {
                if (square.smallestX <= xMousePos && xMousePos <= square.biggestX &&
                    square.smallestY <= yMousePos && yMousePos <= square.biggestY) {
                    std::cout << "Square CLICKED at (" << xMousePos << ", " << yMousePos << ")\n";
                    square.b = 0;
                    square.g = 0;
                    redTracker.push_back(square);
                    break;
                }
            }
        }
    }

    // dispatch methods for glfw 
    static void key_callback_dispatch(GLFWwindow* window, int key, int scancode, int action, int mods) {
        RaycastingApp* app = static_cast<RaycastingApp*>(glfwGetWindowUserPointer(window));
        if (app) app->key_callback(key, action);
    }

    static void mouse_callback_dispatch(GLFWwindow* window, int button, int action, int mods) {
        RaycastingApp* app = static_cast<RaycastingApp*>(glfwGetWindowUserPointer(window));
        if (app) app->mouse_callback(button, action);
    }
};


int main() {
    RaycastingApp app;
    app.run();
    return 0;
}