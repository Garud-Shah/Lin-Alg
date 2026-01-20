#include <iostream>
#include <vector>
#include <string>
using namespace std;
bool in_bounds(int n, int size){
    return ((n >= 0) && (n < size));
}
long long int gcd_euclid(long long int i1, long long int i2){
    long long int INTCOPY_1 = i1;
    long long int INTCOPY_2 = i2;
    while (true){
        if (INTCOPY_1 == 0){
            return INTCOPY_2;
        } else if (INTCOPY_2 == 0){
            return INTCOPY_1;
        } else if (INTCOPY_1 >= INTCOPY_2){
            INTCOPY_1 %= INTCOPY_2;
        } else {
            INTCOPY_2 %= INTCOPY_1;
        }
    }
}
long long absolute(long long x){
    if (x >= 0){
        return x;
    } else {
        return -x;
    }
}
class frac {
    private:
        long long int numerator, denominator;
        void simplify(){
            if (denominator == 0){
                throw("E: Fractions must have non-zero denominator!\n");
            }
            if (numerator != 0){
                if (denominator < 0){
                    numerator *= -1;
                    denominator *= -1;
                }
                long long int gcd = gcd_euclid(absolute(numerator), absolute(denominator));
                numerator /= gcd;
                denominator /= gcd;
            } else {
                denominator = 1;
            }
        }
    public:
        frac(long long int num, long long int denom): numerator(num), denominator(denom) {
            simplify();
        }
        frac(long long int n): numerator(n), denominator(1) {}
        void negate(){
            numerator *= -1;
        }
        void mult_inv(){
            long long tmp = denominator;
            denominator = numerator;
            numerator = tmp;
            simplify();
        }
        frac operator+(frac f2){
            long long add_nm = numerator * f2.denominator + denominator*f2.numerator;
            long long add_dn = f2.denominator*denominator;
            return frac(add_nm, add_dn);
        }
        frac operator-(frac f2){
            frac neg_frac = f2;
            neg_frac.negate();
            return (frac(numerator, denominator) + neg_frac);
        }
        frac operator*(frac f2){
            long long num = numerator*f2.numerator;
            long long den = denominator*f2.denominator;
            return frac(num, den);
        }
        frac operator/(frac f2){
            frac flip_frac = f2;
            flip_frac.mult_inv();
            return (frac(numerator, denominator)*flip_frac);
        }
        bool operator==(frac f2){
            return (
                (numerator==f2.numerator) && 
                (denominator==f2.denominator)
            );
        }
        bool operator!=(frac f2){
            return !(
                (numerator==f2.numerator) && 
                (denominator==f2.denominator)
            );
        }
        bool is_zero(){
            return (numerator == 0);
        }
        string get_str(){
            if (denominator != 1){
                return ("\\frac{"+to_string(numerator)+"}{"+to_string(denominator)+"}");
            } else {
                return (""+to_string(numerator)+"");
            }
        }
};
class vec {
    private:
        vector<frac> components;
        int dimension;
    public:
        vec(vector<frac> comp_vec): components(comp_vec), dimension(comp_vec.size()){}
        frac get_readout_elem(int i){
            if (!in_bounds(i, dimension)){
                throw("E: Cannot read out-of-bounds member of vector.\n");
            }
            return components[i];
        }
        int dim(){
            return dimension;
        }
        bool is_zero(){
            for (auto i: components){
                if (!i.is_zero()){
                    return false;
                }
            }
            return true;
        }
        void swap_rows(int row_1, int row_2){
            frac buff = components[row_2];
            components[row_2] = components[row_1];
            components[row_1] = buff;
        }
        void add_scaled_row_to_row(int row_from, int row_modify, frac scale){
            components[row_modify] = components[row_modify] + components[row_from]*scale;
        }
        void scale_row(int row, frac scale){
            components[row] = components[row]*scale;
        }
        vec operator+(vec v2){
            if (v2.dimension != dimension){
                throw("E: Cannot add or subtract vectors with different dimension!\n");
            }
            vector<frac> new_vec;
            for (int i=0; i<dimension; i++){
                frac new_comp = components[i] + v2.components[i];
                new_vec.push_back(new_comp);
            }
            return vec(new_vec);
        }
        vec operator-(vec v2){
            if (v2.dimension != dimension){
                throw("E: Cannot add or subtract vectors with different dimension!\n");
            }
            vector<frac> new_vec;
            for (int i=0; i<dimension; i++){
                frac new_comp = components[i] - v2.components[i];
                new_vec.push_back(new_comp);
            }
            return vec(new_vec);
        }
        frac operator*(vec v2){
            frac running_total = 0;
            for (int i=0; i<dimension; i++){
                frac add = components[i]*v2.components[i];
                running_total = add + running_total;
            }
            return running_total;
        }
        vec operator*(frac f){
            vector<frac> new_vec;
            for (int i=0; i<dimension; i++){
                frac new_comp = components[i]*f;
                new_vec.push_back(new_comp);
            }
            return vec(new_vec);
        }
        vec operator/(frac f){
            vector<frac> new_vec;
            for (int i=0; i<dimension; i++){
                frac new_comp = components[i]/f;
                new_vec.push_back(new_comp);
            }
            return vec(new_vec);
        }
};
// vec unit_vec(int i, int dimension){
//     vec
// }
class matrix {
    private:
        vector<frac> vec_set;
        int rows; int cols;
        frac readout(int row, int col){
            if (!in_bounds(row, rows)){
                throw("E: Cannot read out-of-bounds member of matrix.\n");
            }
            if (!in_bounds(col, cols)){
                throw("E: Cannot read out-of-bounds member of matrix.\n");
            }
            int index = row * cols + col;
            /* 
                Indexing sequence:
                    cl\/
                0 rw -> 0   1   2   3
                1 rw -> 4   5   6   7
                2 rw -> 8   9   10  11
            */
            return vec_set[index];
        }
        vec get_row(int row){
            if (!in_bounds(row, rows)){
                throw("E: Cannot read out-of-bounds row or column of matrix.\n");
            }
            vector<frac> vc;
            for (int i=0; i<cols; i++){
                vc.push_back(readout(row, i));
            }
            return vec(vc);
        }
        vec get_col(int col){
            if (!in_bounds(col, cols)){
                throw("E: Cannot read out-of-bounds row or column of matrix.\n");
            }
            vector<frac> vc;
            for (int i=0; i<rows; i++){
                vc.push_back(readout(i, col));
            }
            return vec(vc);
        }
        void push_into_row(vector<frac>&push_vector, int push_row){
            if (!in_bounds(push_row, rows)){
                throw("E: Attempt to edit out-of-bounds element of matrix.");
            }
            if (push_vector.size() != cols){
                throw("E: Cannot force vector of bad length into row of matrix.");
            }
            for (int i=0; i<cols; i++){
                int index = push_row * cols + i;
                vec_set[index] = push_vector[i];
            }
        }
    public:
        frac get_elem(int row, int col){
            return readout(row, col);
        }
        matrix(vector<frac> vs, int rw, int cl): vec_set(vs), rows(rw), cols(cl){
            if (rw*cl != vs.size()){
                throw("E: Invalid dimensions for matrix.\n");
            }
        }
        int rw(){
            return rows;
        }
        int cl(){
            return cols;
        }
        matrix get_self(){
            return matrix(vec_set, rows, cols);
        }
        matrix operator*(frac fc){
            vector<frac> fracs = {};
            for (int i=0; i<rows; i++){
                for (int j=0; j<cols; j++){
                    frac nw = fc*readout(i, j);
                    fracs.push_back(nw);
                }
            }
            return matrix(fracs, rows, cols);
        }
        matrix operator+(matrix m2){
            if ((m2.rows != rows) && (m2.cols != cols)){
                throw("Cannot add or subtract matrices in distinct vector spaces.\n");
            }
            vector<frac> fracs = {};
            for (int i=0; i<rows; i++){
                for (int j=0; j<cols; j++){
                    frac nw = readout(i, j) + m2.readout(i,j);
                    fracs.push_back(nw);
                }
            }
            return matrix(fracs, rows, cols);
        }
        matrix operator-(matrix m2){
            return (matrix(vec_set, rows, cols)+m2*(-1));
        }
        matrix operator*(matrix m2){
            if (m2.rows != cols){
                throw("Cannot multiply matrices with incompatible domain and range.\n");
            }
            vector<frac> fracs = {};
            for (int i=0; i<rows; i++){
                for (int j=0; j<m2.cols; j++){
                    vec row_curr_m1 = get_row(i);
                    vec col_curr_m2 = m2.get_col(j);
                    frac entry = row_curr_m1*col_curr_m2;
                    fracs.push_back(entry);
                }
            }
            return matrix(fracs, rows, m2.cols);
        }
        void swap_rows(int row_1, int row_2){
            vector<frac> row_1_save, row_2_save;
            for (int i=0; i<cols; i++){
                row_1_save.push_back(readout(row_1, i));
                row_2_save.push_back(readout(row_2, i));
            }
            push_into_row(row_1_save, row_2);
            push_into_row(row_2_save, row_1);
        }
        void scale_row(int row, frac scale){
            for (int i=0; i<cols; i++){
                vec_set[row*cols + i] = vec_set[row*cols + i]*scale;
            }
        }
        void add_scaled_row_to_row(int row_from, int row_modify, frac scale){
            for (int i=0; i<cols; i++){
                vec_set[row_modify*cols + i] = vec_set[row_modify*cols + i] + vec_set[row_from*cols + i]*scale;
            }
        }
        // bool isRREF(){
        //     int bottom_row_with_pivot = -1;
        //     for (int i=0; i<cols; i++){
        //         vec current = get_row(i);
        //         bool is_pivot_row = (current.get_readout_elem(bottom_row_with_pivot+1) == frac(1));
        //         bool is_not_pivot_row = (current.get_readout_elem(bottom_row_with_pivot+1) == frac(0));
        //         if (is_pivot_row){
        //             for (int j=0; j<=bottom_row_with_pivot; j++){
        //                 if (current.get_readout_elem(j) != frac(0)){
        //                     return false;
        //                 }
        //             }
        //             bottom_row_with_pivot++;
        //         } else if (!is_not_pivot_row){
        //             return false;
        //         }
        //         for (int j=(bottom_row_with_pivot+1); j<rows; j++){
        //             if (current.get_readout_elem(j) != frac(0)){
        //                 return false;
        //             }
        //         }
        //     }
        //     return true;
        // }
};
string Gaussian_Solve(matrix& M, vec& post_transform){ // RREF form can be handled by ignoring the return value for "post_transform".
    int col_to_process = 0;
    int row_to_process = 0;
    string log = "";
    while ((row_to_process < M.rw()) && (col_to_process < M.cl())){
        // Get pivot element
        if (row_to_process >= M.rw()){
            break;
        }
        if (col_to_process >= M.cl()){
            break;
        }
        if (M.get_elem(row_to_process, col_to_process) == frac(0)){
            bool need_to_advance = true;
            for (int i=(row_to_process+1); i<M.rw(); i++){
                if (M.get_elem(i, col_to_process) != frac(0)){
                    post_transform.swap_rows(i, row_to_process);
                    M.swap_rows(i, row_to_process);
                    string log_add = "Swapped rows R_"+to_string(i)+" and R_"+to_string(row_to_process);
                    log += (log_add+"\n");
                    need_to_advance = false;
                    break;
                }
            }
            if (need_to_advance){
                col_to_process++;
            }
        } else { // Pivoting time!
            frac sf = frac(1)/(M.get_elem(row_to_process, col_to_process));
            // cout << (M.get_elem(row_to_process, col_to_process)).get_str();
            // cout << (frac(1)/(M.get_elem(row_to_process, col_to_process))).get_str();
            M.scale_row(row_to_process, sf);
            post_transform.scale_row(row_to_process, sf);
            string log_add = "Multiplied row $R_"+to_string(row_to_process+1)+"$ by $"+sf.get_str()+"$";
            log += (log_add+"\\\\\n");
            for (int i=0; i<M.rw(); i++){
                if (i == row_to_process){
                    continue;
                }
                frac scale_factor = frac(-1)*M.get_elem(i, col_to_process);
                post_transform.add_scaled_row_to_row(row_to_process, i, scale_factor);
                M.add_scaled_row_to_row(row_to_process, i, scale_factor);
                string log_add = "Added $"+scale_factor.get_str()+"\\cdot R_"+to_string(row_to_process+1)+ "$ to $R_"+to_string(i)+"$";
                log += (log_add+"\\\\\n");
            }
            row_to_process++; col_to_process++;
        }
        cout << "\n";
        cout << "\\left[\\begin{array}{";
        for (int i=0; i<M.cl(); i++){
            cout <<"c";
        }
        cout << "|c}\n";
        for (int i=0; i<M.rw(); i++){
            for (int j=0; j<M.cl(); j++){
                cout << (M.get_elem(i,j)).get_str() << " & ";
            }
            cout << (post_transform.get_readout_elem(i)).get_str() << " \\\\\n";
        }
        cout << "\\end{array}\\right]\\\\";
    }
    cout << "\n\n";
    return log;
}
vector<frac> to_frc(vector<long long int> integers){
    vector<frac> out;
    for (auto i: integers){
        out.push_back(frac(i));
    }
    return out;
}
vector<frac> to_frc(vector<frac> f){
    return f;
}
int main(){
    // ----------------------------------------------
    //             INPUT SECTION BEGINS
    // ----------------------------------------------
        int rws = 4;
        int cls = 4;
        vector<frac> m1 = {
            frac(1), frac(2), frac(-5), frac(-1),
            frac(-2), frac(-2), frac(6), frac(-2),
            frac(1), frac(0), frac(-1), frac(9),
            frac(0), frac(-1), frac(2), frac(-1)
        };
        vector<frac> output = {
            frac(-3) ,
            frac(-4),
            frac(-7),
            frac(4)
        };
    // ----------------------------------------------
    //              INPUT SECTION ENDS
    // ----------------------------------------------
    matrix mat = matrix(to_frc(m1), rws, cls);
    vec vc = vec(to_frc(output));
    cout << "\n";
    cout << "\\left[\\begin{array}{";
    for (int i=0; i<mat.cl(); i++){
        cout <<"c";
    }
    cout << "|c}\n";
    for (int i=0; i<mat.rw(); i++){
        for (int j=0; j<mat.cl(); j++){
            cout << (mat.get_elem(i,j)).get_str() << " & ";
        }
        cout << (vc.get_readout_elem(i)).get_str() << " \\\\\n";
    }
    cout << "\\end{array}\\right]\\\\";
    cout << Gaussian_Solve(mat, vc);
    
    // for (int i=0; i<rws; i++){
    //     for (int j=0; j<cls; j++){
    //         cout << (mat.get_elem(i,j)).get_str() << " ";
    //     }
    //     cout << (vc.get_readout_elem(i)).get_str() << "\n";
    // }
}