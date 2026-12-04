
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "mathlib/math.h"

#define SCREEN_WIDTH 64
#define SCREEN_HEIGHT 28

#define THETA_SPACING 0.07
#define PHI_SPACING 0.02

#define R1 1.0
#define R2 2.0
#define K2 5.0

#define K1 (SCREEN_HEIGHT * K2 * 3.0 / (8.0 * (R1 + R2)))

#define ASPECT_RATIO 2.4

void render_frame(float A, float B)
{
    float cosA = cos(A);
    float sinA = sin(A);

    float cosB = cos(B);
    float sinB = sin(B);

    static char output[SCREEN_HEIGHT][SCREEN_WIDTH];
    static float zbuffer[SCREEN_HEIGHT][SCREEN_WIDTH];

    // Initialize buffers.
    for (int j = 0; j < SCREEN_HEIGHT; j++) {
        for (int i = 0; i < SCREEN_WIDTH; i++) {
            output[j][i] = ' ';
            zbuffer[j][i] = 0.0;
        }
    }

    // Torus rendering.
    for (float theta = 0; theta < 2.0 * PI;
         theta += THETA_SPACING) {

        float costheta = cos(theta);
        float sintheta = sin(theta);

        for (float phi = 0; phi < 2.0 * PI;
             phi += PHI_SPACING) {

            float cosphi = cos(phi);
            float sinphi = sin(phi);

            float circlex = R2 + R1 * costheta;
            float circley = R1 * sintheta;

            float x =
                circlex * (cosB * cosphi +
                sinA * sinB * sinphi)
                - circley * cosA * sinB;

            float y =
                circlex * (sinB * cosphi -
                sinA * cosB * sinphi)
                + circley * cosA * cosB;

            float z =
                K2 + cosA * circlex * sinphi
                + circley * sinA;

            float ooz = 1.0 / z;

            int xp = (int)(
                SCREEN_WIDTH / 2 +
                K1 * ooz * x * ASPECT_RATIO
            );

            int yp = (int)(
                SCREEN_HEIGHT / 2 -
                K1 * ooz * y
            );

            if (xp >= 0 && xp < SCREEN_WIDTH &&
                yp >= 0 && yp < SCREEN_HEIGHT) {

                float L =
                    cosphi * costheta * sinB
                    - cosA * costheta * sinphi
                    - sinA * sintheta
                    + cosB * (
                        cosA * sintheta
                        - costheta * sinA * sinphi
                    );

                if (L > 0.0) {
                    if (ooz > zbuffer[yp][xp]) {

                        zbuffer[yp][xp] = ooz;

                        int luminance_index = (int)(L * 8);

                        if (luminance_index > 11)
                            luminance_index = 11;

                        output[yp][xp] =
                            ".,-~:;=!*#$@"[luminance_index];
                    }
                }
            }
        }
    }

    // Print frame.
    printf("\x1b[H");

    for (int j = 0; j < SCREEN_HEIGHT; j++) {
        for (int i = 0; i < SCREEN_WIDTH; i++) {
            printf("%c", output[j][i]);
        }

        printf("\n");
    }
}

int main(void)
{
    float A = 0.0;
    float B = 0.0;

    int parent_pid = getpid();
    int pid = fork();

    if (pid < 0) {
        printf("fork failed\n");
        exit(1);
    }

    if (pid == 0) {
        // Child process: keyboard listener.
        char input[2];

        while (1) {
            int n = read(0, input, sizeof(input));

            if (n > 0 && (input[0] == 'q' || input[0] == 'Q')) {
                kill(parent_pid);
                exit(0);
            }
        }
    }

    // Parent process: donut animation.
    printf("\x1b[2J");

    while (1) {
        render_frame(A, B);

        A += 0.04;
        B += 0.08;

        pause(1);
    }

    exit(0);
}
