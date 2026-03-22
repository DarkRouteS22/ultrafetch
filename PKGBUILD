# PKGBUILD
# Maintainer: DarkRouteS22
pkgname=ultrafetch
pkgver=1.0.0
pkgrel=1
pkgdesc="Ultrakill style system information fetcher"
arch=('x86_64')
license=('MIT')
depends=('gcc-libs' 'glibc')
makedepends=('cmake' 'make' 'gcc')
sha256sums=('SKIP')

build() {
    cd "$srcdir/$pkgname"
    mkdir -p build
    cd build
    cmake .. -DCMAKE_INSTALL_PREFIX=/usr
    make
}

package() {
    cd "$srcdir/$pkgname/build"
    make DESTDIR="$pkgdir" install
}