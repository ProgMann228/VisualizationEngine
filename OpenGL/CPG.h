#pragma once

#define _USE_MATH_DEFINES

#include <vector>
#include <cmath>

#include "ICPG.h"

constexpr float PI = 3.14159265358979323846f;

class CPG : public ICPG {

public:
    int n;
    std::vector<float> theta;
    std::vector<float> omega;
    std::vector<std::vector<float>> K;
    std::vector<std::vector<float>> phi;

    float A = 150.3f;

    CPG(int n) : n(n) {
        theta.resize(n, 0.0f);
        omega.resize(n, 2 * PI * 1.5f);

        K.resize(n, std::vector<float>(n, 0.0f));
        phi.resize(n, std::vector<float>(n, 0.0f));

        for (int i = 0; i < n - 1; i++) {
            K[i][i + 1] = 5;
            K[i + 1][i] = 5;

            phi[i][i + 1] = 0.4f;
            phi[i + 1][i] = -0.4f;
        }
    }

    void step(float dt) override {

        std::vector<float> dtheta(n, 0.0f);

        for (int i = 0; i < n; i++) {
            dtheta[i] = omega[i];

            for (int j = 0; j < n; j++) {
                dtheta[i] += K[i][j] * sin(theta[j] - theta[i] - phi[i][j]);
            }
        }

        for (int i = 0; i < n; i++) {
            theta[i] += dt * dtheta[i];
        }
    }

    CPGOutput getOutput() const override
    {
        CPGOutput output;
        output.values.resize(n);

        for (int i = 0; i < n; i++) {
            output.values[i] = A * cos(theta[i]);
        }

        return output;
    }
};