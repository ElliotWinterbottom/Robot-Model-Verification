#include <dqrobotics/robots/FrankaEmikaPandaRobot.h>
#include <dqrobotics/interfaces/coppeliasim/DQ_CoppeliaSimInterfaceZMQExperimental.h>
#include <FrankaPandaModel/franka_model.h>
#include <fstream>

#include <ButterworthFilter.h>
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
    vi->load_model("/root/cpp_workspace/coppeliasim_models/franka_panda/FrankaEmikaPandaMinimalJointFrictionWithZero.ttm","/FrankaPanda");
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

    std::fstream joint_torque_data_file("/root/cpp_workspace/data/torque_data.csv",fstream::out|fstream::trunc);
    std::fstream joint_motion_data_file("/root/cpp_workspace/data/motion_data.csv",fstream::out|fstream::trunc);

    int n = 200;

    // data collection
    MatrixXd torque_data(n,7);
    MatrixXd torque_filtered_data(n,7);

    MatrixXd q_data(n,7);
    MatrixXd q_dot_unfiltered_data(n,7);
    MatrixXd q_dot_filtered_data(n,7);


    vi->start_simulation();
    for (int i = 0; i < n; ++i) {
        Vector<double,7> q_dot_d = generate_sinusoidal_joint_trajectory(7,0.5*EIGEN_PI,0.1,i*dt);
        vi->set_joint_target_velocities(jointnames,q_dot_d);

        vi->trigger_next_simulation_step();

        q_dot_unfiltered_data.row(i) = vi->get_joint_velocities(jointnames);  // calculates the acceleration at step i-1
        torque_data.row(i) = vi->get_joint_forces(jointnames);
        q_data.row(i) = vi->get_joint_positions(jointnames);
    }

    int bw_order = 10;

    DQ_dynamics::ButterworthFilter bw_filter(bw_order,1,dt);
    for (int i=0; i<q_dot_unfiltered_data.cols();i++) {
            q_dot_filtered_data.col(i) = bw_filter.filter(q_dot_unfiltered_data.col(i));
            torque_filtered_data.col(i) = bw_filter.filter(torque_data.col(i));
    }


    // data processing
    Vector<double,7> q_dot_m1 = VectorXd::Zero(7);
    Vector<double,7> q_dot_m2 = VectorXd::Zero(7);
    Vector<double,7> q_dot = VectorXd::Zero(7);

    Vector<double,7> q_m1  = VectorXd::Zero(7);

    const  bool use_filter_data= false;
    for (int i=0; i<q_data.rows();i++) {
        std::cout<<"check 1" << std::endl;


        q_dot_m2 = q_dot_m1;
        q_dot_m1 = q_dot;

        if (use_filter_data) {
            q_dot= q_dot_filtered_data.row(i);
        }
        else {
            std::cout<<"check 1.1" << std::endl;
            q_dot= q_dot_unfiltered_data.row(i);
        }
        std::cout<<"check 1.2" << std::endl;

        if (i==0){}
        else {
            q_m1 = q_data.row(i-1);
            Vector<double,7> q_ddot_m1 = (q_dot - q_dot_m2)/(2*dt); // centred diff approximation
            Vector<double,7> calculated_torque_m1 = MassMatrix(q_m1)*q_ddot_m1+CoriolisMatrix(q_m1,q_dot_m1)*q_dot_m1+GravityVector(q_m1);
            Vector<double,14> torque_export_vector;
            Vector<double,14> motion_export_vector;
            std::cout<<"check 1" << std::endl;

            if (!use_filter_data){
                torque_export_vector << calculated_torque_m1, torque_data.row(i-1).transpose();
                motion_export_vector << q_ddot_m1, q_dot_unfiltered_data.row(i-1).transpose();
            }
            else {
                torque_export_vector << calculated_torque_m1, torque_filtered_data.row(i-1).transpose();
                motion_export_vector << q_ddot_m1, q_dot_filtered_data.row(i-1).transpose();
            }

            write_vector_to_csv(joint_torque_data_file,torque_export_vector);
            write_vector_to_csv(joint_motion_data_file,motion_export_vector);
            std::cout<<"i = "<<i<<std::endl;
        }




    }



    vi->stop_simulation();
}