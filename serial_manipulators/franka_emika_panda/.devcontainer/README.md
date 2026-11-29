# The .devcontainer file
## File structure 
This folder can be copied and pasted in its entirety between CLion projects.
The structure of this folder is as follows:
- **devcontainer.json** 
This is the equivalent of a compose.yaml but for development inside of docker containers. 
Command are commented but for more info see [here](https://containers.dev/implementors/json_reference/).
- **Dockerfile** 
A standard dockerfile which runs a multistage build pulling from both:
murilomarinho/sas:jazzy and mcr.microsoft.com/devcontainers/cpp:noble
It also includes terminator for ease of working with ROS2.
- **fastrtps_profile.xml** 
This file is used in setting the communications config of ROS2. This prevents the use of --net=host. 
For more info on this see [here](https://ros2-tutorial.readthedocs.io/en/latest/docker/index.html#stop-with-the-net-host-for-everything).
- **reinstall-cmake.sh**
I have zero idea why this is here it just appears whenever you run the container. If it ain't broke :) 

## Using the devcontainer
To run this devcontainer place the whole .devcontainer directory inside your project directory.

> [!WARNING]
> Running this devcontainer will bind mount the files in your current working directory. That is **ALL** the files that are visible in the project view. This may make your file read only when not in the container. Take care that only the files you want to bind mount are open BEFORE following the instructions below.

Then, open the devcontainer.json and find the blue box icon in the left hand gutter (next to the line numbers). 
Click on it. This should open a menu from which you should click ```Create Dev Container and Mount Sources... -> CLion```

This will begin the building of the container image. The image has a lot of stuff in it so this can take up to 10 mins.
Don't worry, it will take only a few seconds the next time. After that an option should show up above the services tab at the bottom of the screen prompting you to connect to the container.
If it does not open the services tab, navigate to devcontainers, find your newly built image and press the button marked "open devcontainer"

## Tips and tricks 
### Using ROS2
When using ros2 I find it useful to work in the terminator terminal. To open this from CLion open an IDE bash terminal and simply enter:

```terminator```

It also helps if the IDE is aware of the packages included by ROS2's build system. I've found that, after including the libraries in CMakeLists.txt and package.xml building with the command:

```colcon build --cmake-args -DCMAKE_EXPORT_COMPILE_COMMANDS=ON ```

and then right-clicking on the CMakeLists.txt file and selecting reload Cmake project the IDE suddenly knows where everything is. I have had mixed results with this however so am all ears for a better solution. (This partial solution comes from [here](https://www.jetbrains.com/help/clion/ros2-tutorial.html#build-ws))

If you'd like to see some examples of the ways that a dev container for CLion can be customised, check out
their github repo on the topic [here](https://github.com/JetBrains/devcontainers-examples)