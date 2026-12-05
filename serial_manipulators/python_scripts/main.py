# This is a sample Python script.

# Press Shift+F10 to execute it or replace it with your code.
# Press Double Shift to search everywhere for classes, files, tool windows, actions, and settings.
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.lines import lineStyles, Line2D
from numpy.ma.core import equal


def main():
    # Use a breakpoint in the code line below to debug your script.
    data = np.loadtxt("../franka_emika_panda/data/torque_data.csv", dtype=float, delimiter=",")

    fig, ax = plt.subplots(4,2, sharex=True)
    fig2, ax2 = plt.subplots(4,2, sharex = True)

    # overall settings
    initial_datapoint = 0
    setting_label = "(Mujocu no filter i0=0 minimal friction model)" #
    file_label = "(mujocu_no_filter_i0_0_min_friction)" #

    # TORQUE PLOT
    legend_lines = [Line2D([0], [0], color='black', linestyle='--'),
                Line2D([0], [0], color='black', linestyle='-')]
    i = 0
    colors = np.array(["tab:blue", "tab:orange", "tab:green","tab:red","tab:purple","tab:brown","tab:pink"])
    tags = np.array(["q0", "q1", "q2","q3","q4","q5","q6"])
    for axis in ax.ravel():
        if i!= 7:
            axis.plot(data[initial_datapoint:, i], label="calculated", color= colors[i], linestyle="dashed")
            axis.plot(data[initial_datapoint:, i+7], label="simulated", color= colors[i], linestyle="solid")
            axis.annotate(tags[i], (1, 1), xycoords='axes fraction',
                              xytext=(-2, -0.5), textcoords='offset fontsize',
                              fontsize='small', verticalalignment='top', fontfamily='serif',
                              bbox=dict(facecolor='none', edgecolor='none', pad=3.0))
        else:
            fig.delaxes(axis)
        if i==0:
            axis.set(ylabel="Torque (Nm)")
        i = i+1

    fig.legend(legend_lines,['calculated','simulated'], loc='lower right',bbox_to_anchor = (0.85,0.1), fontsize = 'large')
    fig.subplots_adjust(hspace=0.1,wspace=0.3)
    fig.text(0.3,0.04,'datapoint',ha = 'center')
    fig.suptitle("TORQUE \n "+ setting_label)
    fig.savefig("torque_fig"+file_label+".svg", format='svg')
    fig.show()


    data2 = np.loadtxt("../franka_emika_panda/data/motion_data.csv", dtype=float, delimiter=",")
    fig2, ax2 = plt.subplots(4,2, sharex = True)
    j = 0
    for axis in ax2.ravel():
        if j !=7:
            axis.plot(data2[initial_datapoint:,j],label = "acceleration", color= colors[j], linestyle = "dashed")
            axis.plot(data2[initial_datapoint:,j+7],label = "velocities", color= colors[j], linestyle = "solid")
            axis.annotate(tags[j], (1, 1), xycoords='axes fraction',
                          xytext=(-2, -0.5), textcoords='offset fontsize',
                          fontsize='small', verticalalignment='top', fontfamily='serif',
                          bbox=dict(facecolor='none', edgecolor='none', pad=3.0))
        else:
            fig2.delaxes(axis)
        if j == 0:
            axis.set(ylabel="Torque (Nm)")
        j = j + 1

    fig2.subplots_adjust(hspace=0.1, wspace=0.3)
    fig2.text(0.3,0.04,'datapoint',ha = 'center')
    fig2.suptitle("q_ddot and q_dot \n "+ setting_label)
    fig2.savefig("motion_fig_"+file_label+".svg", format='svg')
    fig2.legend(legend_lines,['acceleration','velocity'], loc='lower right',bbox_to_anchor = (0.85,0.1), fontsize = 'large')
    fig2.show()

# Press the green button in the gutter to run the script.
if __name__ == '__main__':
    main()

# See PyCharm help at https://www.jetbrains.com/help/pycharm/
