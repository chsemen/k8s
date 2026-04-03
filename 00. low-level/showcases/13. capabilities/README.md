1. suid

run as root

docker run -it --rm --name caps --user 1000:1000 --sysctl net.ipv4.ip _unprivileged_port_start=1024 caps

fix: --security-opt=no-new-privileges, k8s: allowPrivilegesEscalation: false

docker run -it --rm --name caps --user 1000:1000 --security-opt=no-new-privileges --sysctl net.ipv4.ip _unprivileged_port_start=1024 caps

2. file caps

run with advanced caps

docker run -it --rm --name caps --user 1000:1000 --security-opt=no-new-privileges --sysctl net.ipv4.ip _unprivileged_port_start=1024 caps

fix

docker run -it --rm --name caps --user 1000:1000 --cap-drop=all --sysctl net.ipv4.ip_unprivileged_port_start=1024 caps

===================================================================================

Total: 

docker run -it --rm --name caps --user 1000:1000 --cap-drop=all --cap-add=... --security-opt=no-new-privileges --sysctl net.ipv4.ip_unprivileged_port_start=1024 caps

====================================================================================

```sh
kubectl -n enforcens debug -it pod/httpd --image ubuntu --target httpd --custom=custom.json -- /bin/bash
```