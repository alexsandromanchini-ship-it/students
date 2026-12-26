#include <stdio.h>

int main(void)
{
    double h, w, d;
    double rho_dsp, rho_dvp, rho_wood;

    printf("Enter height, width and depth (cm): ");
    if (scanf("%lf %lf %lf", &h, &w, &d) != 3 ||
        h < 180 || h > 220 ||
        w < 80  || w > 120 ||
        d < 50  || d > 90) {
        printf("Invalid dimensions.\n");
        return 1;
    }

    printf("Enter densities: DSP, DVP, wood (kg/m^3): ");
    if (scanf("%lf %lf %lf", &rho_dsp, &rho_dvp, &rho_wood) != 3 ||
        rho_dsp <= 0 || rho_dvp <= 0 || rho_wood <= 0) {
        printf("Invalid densities.\n");
        return 1;
    }

    /* Count shelves while h is still in centimeters. */
    int shelves = 0;
    for (int level = 40; level < h; level += 40) {
        shelves++;
    }

    h /= 100.0;
    w /= 100.0;
    d /= 100.0;

    const double t_dsp  = 0.015;
    const double t_dvp  = 0.005;
    const double t_wood = 0.010;

    double v_back   = h * w * t_dvp;
    double v_sides  = 2 * h * d * t_dsp;
    double v_covers = 2 * w * d * t_dsp;
    double v_doors  = h * w * t_wood;  /* w is the total width of both doors */
    double v_shelves = shelves * (w - 2 * t_dsp) * d * t_dsp;

    double mass = rho_dvp  * v_back
                + rho_dsp  * (v_sides + v_covers + v_shelves)
                + rho_wood * v_doors;

    printf("Number of shelves: %d\n", shelves);
    printf("Cabinet mass: %.2f kg\n", mass);

    return 0;
}
