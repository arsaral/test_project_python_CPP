# torch_demo.py
import torch

def torch_add_and_mean(a, b):
    """
    Simple PyTorch usage:
    1. Create a tensor
    2. Perform a tensor operation
    3. Return a Python scalar
    """
    x = torch.tensor([a, b], dtype=torch.float32)
    y = x + 1.0           # tensor operation
    return y.mean().item()  # convert tensor → Python float