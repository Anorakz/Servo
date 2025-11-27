#ifndef Kalman_filter
#define Kalman_filter

typedef struct {
    double x;  
    double p;  
    double q;  
    double r;  
} KalmanFilter;

extern KalmanFilter Kal_X;
extern KalmanFilter Kal_Y;

void KalmanFilter_Init(KalmanFilter* kf, double initial_value, double Q, double R);
double KalmanFilter_Update(KalmanFilter* kf, double measurement);

#endif
