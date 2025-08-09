import sys
import os
import numpy as np

build_path = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', 'step_cpp', 'build'))
sys.path.append(build_path)

import step_cpp_bindings as cpp
import matplotlib.pyplot as plt
from matplotlib.patches import Circle

if __name__ == "__main__":
    # initial environment state
    state = cpp.initial_state()
    
    actions = [(2, -3)]
    actions_cpp = [cpp.Action(horizontal_step=action[0], vertical_step=action[1]) for action in actions]

    results = []
    for action_cpp in actions_cpp:
        result = cpp.step(state, action_cpp, record=True)
        results.append(result)
        state = result.next_state
    
    results_flattened = [frame for result in results for frame in result.frames]
    # extract controlled-circle positions for plotting
    xCircle = [frame.controlled_circle_state.centerPosition.x for frame in results_flattened]
    yCircle = [frame.controlled_circle_state.centerPosition.y for frame in results_flattened]

    box_edge_length = results_flattened[0].free_box_state.edgeLength
    xBox = [frame.free_box_state.centerPosition.x for frame in results_flattened]
    yBox = [frame.free_box_state.centerPosition.y for frame in results_flattened]
    box_angle = [frame.free_box_state.angle for frame in results_flattened]

    # Draw thin edges; color opposite edges differently
    for xi, yi, theta in zip(xBox, yBox, box_angle):
        c, s = float(np.cos(theta)), float(np.sin(theta))
        u = np.array([c, s])
        v = np.array([-s, c])
        h = box_edge_length / 2.0
        center = np.array([xi, yi])

        v1 = center + h * ( u + v)
        v2 = center + h * (-u + v)
        v3 = center + h * (-u - v)
        v4 = center + h * ( u - v)

        # Opposite edges: (v1-v2) and (v3-v4)
        plt.plot([v1[0], v2[0]], [v1[1], v2[1]], color='tab:blue', linewidth=0.6, alpha=0.3)
        plt.plot([v3[0], v4[0]], [v3[1], v4[1]], color='tab:blue', linewidth=0.6, alpha=0.3)
        # Opposite edges: (v2-v3) and (v4-v1)
        plt.plot([v2[0], v3[0]], [v2[1], v3[1]], color='tab:red', linewidth=0.6, alpha=0.3)
        plt.plot([v4[0], v1[0]], [v4[1], v1[1]], color='tab:red', linewidth=0.6, alpha=0.3)

    ax = plt.gca()
    for i in range(len(xCircle)):
        ax.add_patch(Circle((xCircle[i], yCircle[i]), 0.4, facecolor='none', edgecolor='tab:orange', alpha=0.3))
    plt.plot(xCircle, yCircle, color='grey', marker='o', markersize=2, markeredgewidth=0, alpha=0.3)

    plt.title('Controlled circle trajectory')
    plt.xlim(-2, 2)
    plt.ylim(-2, 2)
    plt.gca().set_aspect('equal', adjustable='box')
    plt.grid(True)
    plt.show()
