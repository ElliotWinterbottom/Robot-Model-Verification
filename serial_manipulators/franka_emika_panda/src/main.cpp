#include <dqrobotics/robots/FrankaEmikaPandaRobot.h>
#include <dqrobotics/interfaces/coppeliasim/DQ_CoppeliaSimInterfaceZMQExperimental.h>
#include <FrankaPandaModel/franka_model.h>
#include <fstream>
using namespace DQ_robotics;
using namespace Eigen;

VectorXd generate_sinusoidal_joint_trajectory(const int &n, const double &omega, const double &magnitude, const double &t)
{

    VectorXd q(n);
    for (int i = 0; i < n; ++i)
    {
        q[i] = magnitude*sin(omega*t);
    }
    return q;
}

void write_vector_to_csv(std::fstream &file, const Eigen::VectorXd& vector) {
    const IOFormat CSVFormat (StreamPrecision, DontAlignCols,",",",");
    file<<vector.format(CSVFormat)<<"\n";
}

int main() {
    std::shared_ptr<DQ_CoppeliaSimInterfaceZMQExperimental> vi = std::make_shared<DQ_CoppeliaSimInterfaceZMQExperimental>();
    vi->connect();
    vi->load_model("/root/cpp_workspace/coppeliasim_models/franka_panda/FrankaEmikaPanda.ttm","/FrankaPanda");
    vi->set_object_pose("/FrankaPanda",1+E_*0.5*(0.070*k_));
    std::vector<std::string> jointnames = vi->get_jointnames_from_parent_object("/FrankaPanda");
    vi->remove_child_script_from_object("/FrankaPanda");

    vi->set_joint_modes(jointnames, DQ_CoppeliaSimInterfaceZMQExperimental::JOINT_MODE::DYNAMIC);
    vi->set_joint_control_modes(jointnames, DQ_CoppeliaSimInterfaceZMQExperimental::JOINT_CONTROL_MODE::VELOCITY);
    vi->enable_dynamics(true);
    vi->set_engine(DQ_CoppeliaSimInterfaceZMQExperimental::ENGINE::MUJOCO); // Bullet misbehaves
    const double dt = 0.05; // should be 10 times faster that
    vi->set_simulation_time_step(dt);

    vi->set_stepping_mode(true);

    std::fstream joint_data_file("/root/cpp_workspace/data/torque_data.csv"); // tau_sim, tau_cal

    // Testing vars
    Vector<double,7> q_dot_m1 = VectorXd::Zero(7);
    Vector<double,7> q_dot_m2 = VectorXd::Zero(7);
    Vector<double,7> q_dot = VectorXd::Zero(7);

    Vector<double,7> q_m1  = VectorXd::Zero(7);
    Vector<double,7> torque_m1  = VectorXd::Zero(7);


    vi->start_simulation();
    for (int i = 0; i < 200; ++i) {
        Vector<double,7> q_dot_d = generate_sinusoidal_joint_trajectory(7,0.5*EIGEN_PI,0.1,i*dt);
        vi->set_joint_target_velocities(jointnames,q_dot_d);

        vi->trigger_next_simulation_step();

        Vector<double,7> q = vi->get_joint_positions(jointnames) ;
        Vector<double,7> torque = vi->get_joint_forces(jointnames);

        q_dot_m2 = q_dot_m1;
        q_dot_m1 = q_dot;
        q_dot=vi->get_joint_velocities(jointnames);


        if (i==0) {
         // ignore first iteration as centered difference produces the value for the acceleration at t = -1*dt
        }
        else{

            Vector<double,7> q_ddot_m1 = (q_dot-q_dot_m2)/(2*dt);  // calculates the acceleration at step i-1
            // using the model, calculate the torque at the previous timestep:
            Vector<double,7> torque_m1_calculated = MassMatrix(q_m1)*q_ddot_m1 + CoriolisMatrix(q_m1,q_dot_m1)*q_dot_m1 + GravityVector(q_m1);
            Vector<double,21> joint_data;
            joint_data <<torque_m1, torque_m1_calculated,q_ddot_m1;
            write_vector_to_csv(joint_data_file,joint_data);
        }
        torque_m1 = torque;
        q_m1 = q;

    }

    vi->stop_simulation();
}