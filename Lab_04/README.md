Copy the binary to the target filesystem:
cp hello_world /usr/bin/hello_world
chmod +x /usr/bin/hello_world

Add it to the QNX boot script:
# In .build file declare the binary
/usr/bin/hello_world = hello_world

# In the [+script] startup section
[+script] startup-script = {
    /usr/bin/hello_world
}

Rebuild the image:
mkifs image.build image.ifs
