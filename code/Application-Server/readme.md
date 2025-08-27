# Application Server
## 1. File Structure
```bash
Application-Server
│
├── app
│   ├── __init__.py
│   ├── main.py
│   ├── .env
│   │ 
│   ├── config
│   │   ├── __init__.py
│   │   └── dev_eui_list.py
│   │ 
│   ├── repository
│   │   ├── __init__.py
│   │   ├── cache.py
│   │   └── connection_set.py
│   │ 
│   ├── routers
│   │   ├── __init__.py
│   │   ├── bridge.py
│   │   ├── node.py
│   │   └── visualization.py
│   │ 
│   ├── schemas
│   │   ├── __init__.py
│   │   ├── downlink.py
│   │   ├── node_info.py
│   │   └── uplink.py
│   │ 
│   ├── services
│   │   ├── __init__.py
│   │   ├── bridge.py
│   │   ├── node.py
│   │   └── visualization.py
│   │ 
│   ├── templates
│   │   └── network_graph.html
│   │ 
│   └── utils
│       ├── __init__.py
│       ├── __pycache__
│       └── downlink.py
│ 
├── Dockerfile
├── requirements.txt
├── readme.md
└── .gitignore
```

<br/>

## 2. Development Environment
- Windows 11
- Windows Subsystem for Linux 2(WSL2)
- Ubuntu 20.04.6 
- Visual Studio Code

<br/>

## 3. Deployment Tools
- Docker
- Google Cloud Run

<br/>

## 4. Setting Up Docker
- __Dependency__
    ```
    Install Docker Desktop for Windows 4.19.0

    Client: Docker Engine - Community
    Cloud integration: v1.0.31
    Version:           23.0.5
    API version:       1.42
    Go version:        go1.19.8
    Git commit:        bc4487a
    Built:             Wed Apr 26 16:17:45 2023
    OS/Arch:           linux/amd64
    Context:           default

    Server: Docker Desktop
    Engine:
    Version:          23.0.5
    API version:      1.42 (minimum version 1.12)
    Go version:       go1.19.8
    Git commit:       94d3ad6
    Built:            Wed Apr 26 16:17:45 2023
    OS/Arch:          linux/amd64
    Experimental:     false
    containerd:
    Version:          1.6.20
    GitCommit:        2806fc1057397dbaeefbea0e4e17bddfbd388f38
    runc:
    Version:          1.1.5
    GitCommit:        v1.1.5-0-gf19387a
    docker-init:
    Version:          0.19.0
    GitCommit:        de40ad0

<br/>

- __How to use Docker in WSL2__
    - [Turn on Docker Desktop WSL2](https://docs.docker.com/desktop/windows/wsl/#turn-on-docker-desktop-wsl-2)
    - [Enable Docker support in WSL 2 distros](https://docs.docker.com/desktop/windows/wsl/#enabling-docker-support-in-wsl-2-distros)

<br/>

## 5. Setting Up Project
- __Dependency__
    - Python 3.8.10
    - pip 20.0.2
    - [requirements.txt](./requirements.txt)

<br/>

- __Setup Process__
    - The setup should be performed within the WSL2 distro with Docker installed.
        ```bash
        # Clone the github repository
        $ git clone https://github.com/MINJILEE-PURDUE/KSW_2023_Spring_Program.git
        $ cd 'Implement Our Thinking'/code/Application-Server

        # Set up python3
        $ sudo apt-get update
        $ sudo apt-get upgrade python3
        $ python3 --version # It should be 3.8.10

        # Set up a virtual environment and activate it.
        $ python3 -m venv ./venv
        $ source ./venv/bin/activate

        # Install required modules
        $ pip install -r requirements.txt
        ```

- __Making `.env` file__

    `.env` file is required for running the server. If you request me, I will send it to you.

<br/>

## 6. Setting Up Google Cloud Run
Google Cloud Run account is required to set up. If you request me, I will send my Google Cloud Run account to you. The project name for Google Cloud Run is __"ksw-iot-server"__. The service name of Google Cloud Run is __"iot-server"__.

<br/>

- __Dependency__
    ```bash
    Google Cloud SDK 435.0.1
    alpha 2023.06.14
    beta 2023.06.14
    bq 2.0.93
    bundled-python3-unix 3.9.16
    core 2023.06.14
    gcloud-crc32c 1.0.0
    gke-gcloud-auth-plugin 0.5.3
    gsutil 5.24
    kubectl 1.25.9
    minikube 1.30.1
    skaffold 2.4.1
    ```

<br/>

- __Setup Process__
    - [Download the Google Cloud CLI installer(SDK) for Windows.](https://cloud.google.com/sdk/docs/install?hl=en)
    - The setup should be performed after activating the virtual environment in "Application-Server" directory.
        ```bash
        # If you didn't activate the virtual environment, activate it in "Application-Server" directory.
        $ source ./venv/bin/activate

        # Authenticate.
        $ gcloud auth login
        $ gcloud config set project ksw-iot-server
        $ gcloud auth configure-docker

        # Set a deployment region.
        $ gcloud config set run/region us-central1
        ```

<br/>

## 7. Deploying the Application Server
- Before using Docker in the CLI of WSL2 distro, you need to run the Docker Desktop application to start the Docker engine.
    ```bash
    # Build a docker image for linux/amd64
    $ docker buildx build --platform linux/amd64 -t gcr.io/ksw-iot-server/iot-server .
    
    # Push the container image to a container registry.
    $ docker push gcr.io/ksw-iot-server/iot-server

    # Build the container
    $ gcloud run deploy --image gcr.io/ksw-iot-server/iot-server --platform managed
    ```

<br/>

## 8. Using the Web Application
- [Web Application Link](https://iot-server-4i7ldxg47a-uc.a.run.app)
- [Application Server API](https://iot-server-4i7ldxg47a-uc.a.run.app/docs)

<br/>

## 9. Initializing the application server
If you want to restart the entire process for testing again, you should initialize the application server. Click the [link](https://iot-server-4i7ldxg47a-uc.a.run.app/clear).

<br/>

## 10. Trouble Shooting
When the server doesn't work as expected, there are several things you can do.

- Initialize the application server and do the whole process from beginning again.
- Check the Senet dashboard. If the status of notification target is "disabled", change the status to "enabled" as a below picture. Then, initialize the application server and do the whole process from beginning again.
    ![senet_notification](../../image/senet_notification.jpg)