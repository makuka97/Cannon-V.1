#include <iostream>
#include <cmath>
#include <thread>
#include <chrono>
#include <vector>
#include <windows.h> // ✅ for Beep()

using namespace std;

const double G = 9.8;
const int WIDTH = 80;
const int HEIGHT = 25;
const double TIME_STEP = 0.1;
const double TOLERANCE = 3.0; // meters

double computeX(double v, double a, double t) {
    return v * cos(a) * t;
}
double computeY(double v, double a, double t) {
    return v * sin(a) * t - 0.5 * G * t * t;
}

void drawField(const vector<pair<double, double>>& trail,
               double targetDist,
               double maxRange,
               double maxHeight)
{
    cout << "\033[2J\033[1;1H"; // clear terminal

    for (int row = HEIGHT; row >= 0; row--) {
        for (int col = 0; col <= WIDTH; col++) {
            double worldX = (double)col / WIDTH * maxRange;
            double worldY = (double)row / HEIGHT * maxHeight;

            bool drawn = false;

            // draw projectile path
            for (auto& p : trail) {
                if (fabs(p.first - worldX) < maxRange / WIDTH / 2 &&
                    fabs(p.second - worldY) < maxHeight / HEIGHT / 2) {
                    cout << "*";
                    drawn = true;
                    break;
                }
            }

            if (!drawn) {
                if (col == 0 && row == 0)
                    cout << "C"; // cannon
                else if (fabs(worldX - targetDist) < maxRange / WIDTH / 2 && row <= 2)
                    cout << "X"; // target
                else if (row == 0)
                    cout << "_"; // ground
                else
                    cout << " ";
            }
        }
        cout << "\n";
    }
}

void showTitleScreen() {
    cout << "\033[2J\033[1;1H"; // clear

    cout << R"(
  ____    _    _   _  _   _   ___   _   _ 
 / ___|  / \  | \ | || \ | | / _ \ | \ | |
| |     / _ \ |  \| ||  \| || | | ||  \| |
| |___ / ___ \| |\  || |\  || |_| || |\  |
 \____/_/   \_\_| \_||_| \_| \___/ |_| \_|



   WRITTEN BY MICAJAH NORDYKE
  INSPIRED BY CS161 ASSIGNMENT 2
----------------------------------------
         Press ENTER to start!
----------------------------------------
)";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void playLaunchSound() {
    Beep(1200, 40);
    Beep(1600, 60);
    Beep(1800, 80);
}

void playExplosionSound() {
    Beep(300, 60);
    Beep(250, 60);
    Beep(200, 100);
    Beep(180, 120);
    Beep(150, 150);
    Beep(100, 250);
}

int main() {
    showTitleScreen();

    cout << "\033[2J\033[1;1H";
    cout << "=== CANNON ===\n";
    cout << "Try to hit the target (marked 'X') at 200 meters!\n\n";

    const double targetDist = 200.0;
    bool hit = false;
    int attempt = 1;

    while (!hit) {
        double angleDeg, velocity;
        cout << "\nAttempt #" << attempt << "\n";
        cout << "Enter angle (degrees): ";
        cin >> angleDeg;
        cout << "Enter velocity (m/s): ";
        cin >> velocity;

        const double PI = 3.14159265358979323846;
        double angleRad = angleDeg * PI / 180.0;
        double t = 0.0, x = 0.0, y = 0.0;

        double range = (velocity * velocity * sin(2 * angleRad)) / G;
        double maxHeight = (velocity * velocity * pow(sin(angleRad), 2)) / (2 * G);
        if (range < targetDist) range = targetDist * 1.3;

        vector<pair<double, double>> trail;

        // 🔊 Launch sound
        playLaunchSound();

        while (true) {
            x = computeX(velocity, angleRad, t);
            y = computeY(velocity, angleRad, t);
            if (y < 0) y = 0;

            trail.push_back({x, y});
            drawField(trail, targetDist, range, maxHeight * 2.5);
            this_thread::sleep_for(chrono::milliseconds(40)); // faster animation

            if (y <= 0 && t > 0.2)
                break;

            t += TIME_STEP;
        }

        //Explosion sound
        playExplosionSound();

        double landing = x;
        cout << "\nProjectile landed at " << landing << " meters.\n";

        if (fabs(landing - targetDist) <= TOLERANCE) {
            cout << "You hit the target!\n";
            hit = true;
        } else if (landing < targetDist)
            cout << "Too short!\n";
        else
            cout << "Too far!\n";

        attempt++;
    }

    cout << "\nGame over — thanks for playing!\n";
    return 0;
}
