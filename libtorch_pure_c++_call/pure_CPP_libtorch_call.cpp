
/*
copyright by Ali Rıza SARAL

set PATH=C:\libtorch\lib;%PATH%
 
cl /EHsc /std:c++17 ^
 /I C:\libtorch\include ^
 /I C:\libtorch\include\torch\csrc\api\include ^
 pure_CPP_libtorch_call.cpp ^
 /link /LIBPATH:C:\libtorch\lib ^
 torch.lib torch_cpu.lib c10.lib
*/
#include <torch/torch.h>
#include <iostream>

struct Net : torch::nn::Module {
 torch::nn::Linear fc{nullptr};
 
 Net() {
 fc = register_module("fc", torch::nn::Linear(1, 1));
 }
 
 torch::Tensor forward(torch::Tensor x) {
 return fc(x);
 }
};
 
int main() {
 // Create model
 Net model;
 
 // Optimizer (Stochastic Gradient Descent)
 torch::optim::SGD optimizer(model.parameters(), 0.1);
 
 // Training data: y = 2x + 1
 auto x = torch::tensor({{1.0}, {2.0}, {3.0}, {4.0}});
 auto y_true = torch::tensor({{3.0}, {5.0}, {7.0}, {9.0}});
 
 // Training loop
 for (int epoch = 0; epoch < 200; ++epoch) {
 optimizer.zero_grad();
 
 auto y_pred = model.forward(x);
 auto loss = torch::mse_loss(y_pred, y_true);
 
 loss.backward();
 optimizer.step();
 
 if (epoch % 20 == 0) {
 std::cout << "Epoch " << epoch
 << " | Loss: " << loss.item<double>()
 << std::endl;
 }
 }
 
 // Inspect learned parameters
 for (const auto& p : model.parameters()) {
 std::cout << p << std::endl;
 }
 
 return 0;
}
/*
C:\Users\USER\test_project_python_CPP\libtorch_pure_c++_call>set PATH=C:\libtorch\lib;%PATH%

C:\Users\USER\test_project_python_CPP\libtorch_pure_c++_call>pure_CPP_libtorch_call
Epoch 0 | Loss: 56.8027
Epoch 20 | Loss: 0.00470204
Epoch 40 | Loss: 0.00139208
Epoch 60 | Loss: 0.00041269
Epoch 80 | Loss: 0.000122343
Epoch 100 | Loss: 3.627e-05
Epoch 120 | Loss: 1.07523e-05
Epoch 140 | Loss: 3.18771e-06
Epoch 160 | Loss: 9.45163e-07
Epoch 180 | Loss: 2.80137e-07
 1.9998
[ CPUFloatType{1,1} ]
 1.0007
[ CPUFloatType{1} ]
*/
