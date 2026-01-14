#ifndef MATH_ENGINE_H
#define MATH_ENGINE_H

#include <stdint.h>
#include <tinyexpr.h>
#include <BasicLinearAlgebra.h>

namespace Evaluator {

    enum class OpType : uint8_t {
        BASIC,
        TRIG,
        CALCULUS,
        LINEAR_ALGEBRA,
        DIFF_EQ
    };

    enum class BasicOp : uint8_t {
        ADD,
        SUBTRACT,
        MULTIPLY,
        DIVIDE,
        MODULO,
        POWER,
        SQRT,
        ABS,
        NEGATE
    };

    enum class TrigOp : uint8_t {
        SIN,
        COS,
        TAN,
        ASIN,
        ACOS,
        ATAN,
        SINH,
        COSH,
        TANH,
        SEC,
        CSC,
        COT
    };

    enum class CalculusOp : uint8_t {
        DERIVATIVE,
        INTEGRAL,
        LIMIT,
        PARTIAL_DERIVATIVE,
        DOUBLE_INTEGRAL,
        TRIPLE_INTEGRAL
    };

    enum class LinearAlgebraOp : uint8_t {
        MATRIX_ADD,
        MATRIX_SUBTRACT,
        MATRIX_MULTIPLY,
        MATRIX_TRANSPOSE,
        MATRIX_INVERSE,
        MATRIX_DETERMINANT,
        DOT_PRODUCT,
        CROSS_PRODUCT,
        EIGENVALUES,
        EIGENVECTORS,
        MATRIX_RANK,
        LU_DECOMPOSITION,
        QR_DECOMPOSITION
    };

    enum class DiffEqOp : uint8_t {
        SOLVE_ODE_FIRST_ORDER,
        SOLVE_ODE_SECOND_ORDER,
        SOLVE_PDE,
        EULER_METHOD,
        RUNGE_KUTTA_4,
        LAPLACE_TRANSFORM,
        INVERSE_LAPLACE_TRANSFORM
    };

    class Instruction {
    public:
        OpType category;
        uint32_t opCode;
        uint8_t arity;

        Instruction(OpType cat, uint32_t code, uint8_t ar);
    };

    class MathEngine {
    public:
        MathEngine();
        ~MathEngine();

        double evaluateBasicOp(BasicOp op, double a, double b = 0.0);
        double evaluateTrigOp(TrigOp op, double angle);
        double evaluateCalculusOp(CalculusOp op, const char* expr, double x, double h = 1e-6);
        
        template<int rows, int cols>
        BLA::Matrix<rows, cols> evaluateMatrixOp(LinearAlgebraOp op, 
                                                  const BLA::Matrix<rows, cols>& a, 
                                                  const BLA::Matrix<rows, cols>& b);
        
        double evaluateDiffEqOp(DiffEqOp op, const char* expr, double x0, double y0, double xEnd, double step);
        
        bool parseExpression(const char* input, Instruction& outInstruction);
        double execute(const Instruction& instruction, double* args);

    private:
        te_parser* parser;
        
        void initializeParser();
        void cleanupParser();
    };

}  // namespace Evaluator

#endif
