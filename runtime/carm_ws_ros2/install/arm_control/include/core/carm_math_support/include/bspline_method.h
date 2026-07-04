#pragma once

#include <vector>
#include <array>

#define bs_pow2(a) ((a)*(a))
#define E_12 1e-12

// using namespace std;

struct BSplineData{
    double last_u = 0;
    double last_len = 0;
    double length = 0;
    double mini_err = 1e-8;
    double max_iterations = 10;
    BSplineData& operator=(const BSplineData& that){
        last_u = that.last_u;
        last_len = that.last_len;
        length = that.length;
        mini_err = that.mini_err;
        max_iterations = that.max_iterations;
        return *this;
    }
    void reset(){
        last_u = 0;
        last_len = 0;
        length = 0;
        mini_err = 1e-8;
        max_iterations = 10;
    }
};

class BSplineMethod{
private:
    BSplineData bs_data;
public:
    BSplineMethod();
    ~BSplineMethod();

    void interpolateInit(BSplineData& data){
        bs_data = data;
    }
    void reset(){
        bs_data.reset();
    }

    void calUNode ( const std::vector<std::array<double,3>>& ori_pos, std::vector<double>& unode ); 
    void calBSplineControlPos (const std::vector<std::array<double,3>>& ori_pos, 
                                const std::vector<double>& unode,
                                std::vector<std::array<double,3>>& ctrl_pos );
    int findUSpan ( double cur_u, const std::vector<double>& unode );
    void  interpolateOnBSpline (double cur_u, 
                                const std::vector<double>& u, 
                                const std::vector<std::array<double, 3> >& ctrlp,
                                int n, 
                                std::vector<std::array<double, 3> >& output );
    double calLength (const std::vector<double>& u, 
                        const std::vector<std::array<double, 3>>& ctrlp,
                        double uStart, 
                        double uEnd, 
                        double error );

    int getBSplinePoint (std::vector<double>& unodes,
                                    const std::vector<std::array<double,3>>& control_points,
                                    std::array<double,3> next_param,
                                    double time_step,
                                    std::vector<std::array<double,3>>& res_pos);
    /////形参为数组
    void calUNode ( double ( *ori_pos ) [3], int points_nbr, std::vector<double>& unode );
    void calBSplineControlPos ( double ( *ori_pos ) [3], int points_nbr, std::vector<double>& unode,
                            std::vector<double>* ctrl_pos );
    void interpolateOnBSpline ( double cur_u, std::vector<double>& u, std::vector<double>* ctrlp, int pNbr,
                                int degree, int n, double ( *output ) [3] );
private:
    void calTriDiag ( std::vector<double>& a, std::vector<double>& b, std::vector<double>& c, std::vector<double>* teachP,
                    int n, std::vector<double>* ctrl_pos );
    void calBSplineBase ( double cur_u, int i, int n, int degree, double ( *B_base ) [4],
                            const std::vector<double>& unode );
    void intplt4BSpline ( double ( *base ) [4], double ( *pctrl ) [3], double ( *pos ) [3], int n );
    double simpson4BSpline ( const std::vector<double>& u, const std::vector<std::array<double, 3>>& ctrlp, int pnbr, int degree,
                            double uStart, double uEnd, int n );
};