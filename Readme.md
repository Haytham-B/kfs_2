to launch the project using the Dockerfile 

## start the Dockerfile 
docker run -it --rm \
    -v /tmp/.X11-unix:/tmp/.X11-unix \
    -e DISPLAY=$DISPLAY \
    -v $(pwd):/kfs \
    kfs-builder bash

## Once inside the docker 
make
make run