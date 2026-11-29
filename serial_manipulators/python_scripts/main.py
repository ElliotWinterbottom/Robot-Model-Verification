# This is a sample Python script.

# Press Shift+F10 to execute it or replace it with your code.
# Press Double Shift to search everywhere for classes, files, tool windows, actions, and settings.
import numpy as np
import matplotlib.pyplot as plt
from numpy.ma.core import equal


def main():
    # Use a breakpoint in the code line below to debug your script.
    data = np.loadtxt("../franka_emika_panda/data/torque_data.csv", dtype=float, delimiter=",")

    fig, ax = plt.subplots(4,2, sharex=True)
    t = np.linspace(0.05,10,199)

    fig_2, ax2 = plt.subplots()
    ax2.plot(data[:,20])
    fig_2.show()


    ax[0,0].plot(t, data[:,0],label="q0",color="tab:blue",linestyle="dashed")
    ax[0,0].plot(t, data[:,7],label="q0",color="tab:blue",linestyle="solid")
    ax[0][0].annotate("q0",(1,1) ,xycoords='axes fraction',
        xytext=(-2, -0.5), textcoords='offset fontsize',
        fontsize='small', verticalalignment='top', fontfamily='serif',
        bbox=dict(facecolor='none', edgecolor='none', pad=3.0))
    ax[0][0].set(ylabel="Torque (Nm)")

    ax[1,0].plot(t, data[:, 1], label="q1", color="tab:orange", linestyle="dashed")
    ax[1,0].plot(t,data[:,8],label="q1",color="tab:orange",linestyle="solid")
    ax[1][0].annotate("q1",(1,1) ,xycoords='axes fraction',
        xytext=(-2, -0.5), textcoords='offset fontsize',
        fontsize='small', verticalalignment='top', fontfamily='serif',
        bbox=dict(facecolor='none', edgecolor='none', pad=3.0))


    ax[2,0].plot(t, data[:, 2], label="q2", color="tab:green", linestyle="dashed")
    ax[2,0].plot(t, data[:, 9], label="q2", color="tab:green", linestyle="solid")

    ax[2][0].annotate("q2",(1,1) ,xycoords='axes fraction',
        xytext=(-2, -0.5), textcoords='offset fontsize',
        fontsize='small', verticalalignment='top', fontfamily='serif',
        bbox=dict(facecolor='none', edgecolor='none', pad=3.0))


    ax[3,0].plot(t, data[:, 3], label="q0", color="tab:red", linestyle="dashed")
    ax[3,0].plot(t, data[:, 10], label="q0", color="tab:red", linestyle="solid")

    ax[3][0].annotate("q3",(1,1) ,xycoords='axes fraction',
        xytext=(-2, -0.5), textcoords='offset fontsize',
        fontsize='small', verticalalignment='top', fontfamily='serif',
        bbox=dict(facecolor='none', edgecolor='none', pad=3.0))


    ax[0,1].plot(t, data[:, 4], label="q0", color="tab:purple", linestyle="dashed")
    ax[0,1].plot(t, data[:, 11], label="q0", color="tab:purple", linestyle="solid")

    ax[0][1].annotate("q4",(1,0) ,xycoords='axes fraction',
        xytext=(-2, 1.5), textcoords='offset fontsize',
        fontsize='small', verticalalignment='top', fontfamily='serif',
        bbox=dict(facecolor='none', edgecolor='none', pad=3.0))


    ax[1,1].plot(t, data[:, 5], label="q0", color="tab:brown", linestyle="dashed")
    ax[1,1].plot(t, data[:, 12], label="q0", color="tab:brown", linestyle="solid")
    ax[1][1].annotate("q5",(1,0) ,xycoords='axes fraction',
        xytext=(-2, 1.5), textcoords='offset fontsize',
        fontsize='small', verticalalignment='top', fontfamily='serif',
        bbox=dict(facecolor='none', edgecolor='none', pad=3.0))


    ax[2,1].plot(t, data[:, 6], label="q0", color="tab:pink", linestyle="dashed")
    ax[2,1].plot(t, data[:, 13], label="q0", color="tab:pink", linestyle="solid")

    ax[2][1].set(xlabel="Time (s)")
    ax[2][1].annotate("q6",(1,0) ,xycoords='axes fraction',
        xytext=(-2, 1.5), textcoords='offset fontsize',
        fontsize='small', verticalalignment='top', fontfamily='serif',
        bbox=dict(facecolor='none', edgecolor='none', pad=3.0))

    plt.subplots_adjust(hspace=0.1,wspace=0.3)
    plt.delaxes(ax[3][1])

    #ax.plot(t, -data[:,13],label="measured")0
    plt.xlabel("Time (s)")
    plt.savefig("torquefig",format='svg')


    plt.show()

# Press the green button in the gutter to run the script.
if __name__ == '__main__':
    main()

# See PyCharm help at https://www.jetbrains.com/help/pycharm/
