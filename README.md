# NXP linux_libnfc-nci stack

# SOURCE: branch NCI2.0_PN7160: Linux NFC stack for PN7160 NCI2.0 based NXP NFC Controller.
# git clone https://github.com/NXPNFCLinux/linux_libnfc-nci.git -b NCI2.0_PN7160

# Prerequisites:
# sudo apt install libtool automake autoconf

# Generate the configuration script by executing the bootstrap bash script:
./bootstrap

# Call the newly created configure script enabling the generation of the Makefile
./configure

# Build
make

# Install the library
sudo make install
