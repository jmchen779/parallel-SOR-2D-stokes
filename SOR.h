

double compute_u_residual(double* u, int N, bool red);
double compute_v_residual(double* v, int N, bool red);
double compute_P_residual(double* P, int N, bool red);
double compute_u_upper_boundary_residual(double* u, int N, int i);
double compute_u_lower_boundary_residual(double* u, int N, int i);
double compute_u_left_boundary_residual(double* u, int N, int i);
double compute_u_right_boundary_residual(double* u, int N, int i);
double compute_v_left_boundary_residual(double* v, int N, int i);
double compute_v_right_boundary_residual(double* v, int N, int i);
double compute_P_left_boundary_residual(double* p, int N, int i);
double compute_P_upper_boundary_residual(double* p, int N, int i);
double compute_P_lower_boundary_residual(double* p, int N, int i);