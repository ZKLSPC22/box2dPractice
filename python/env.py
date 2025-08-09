import step_cpp_bindings

class Env:
    def __init__(self):
        self.actions = [-2, -1, 0, 1, 2]
        self.state = step_cpp_bindings.initial_state()
        
    def step(self, action):
        self.state = step_cpp_bindings.step(self.state, action)
        return self.state
