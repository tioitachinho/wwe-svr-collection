# A unica lista de versoes dos ports: o pacote, os SOURCE.txt, as novidades e as conferencias saem daqui.
# Releases Windows oficiais dos ports (SHA-256 confirmados na API do GitHub; ver BUILD.md) e a fonte correspondente.
$portReleases = [ordered]@{
    '2007' = @{ Sha256 = 'e93932877b5617cbeb8a6cc24395f2e1d17c7d69ddbfc742ba7bd52eec29ed4e'; Name = 'SVR2007-NATIVE'; Version = 'v3.2'
                Repo = 'https://github.com/nefariousjosiah/WWE-SVR2007-RECOMP'; Commit = '4d6ab222614666856c2958b0b7bda3c61ad5de04'
                License = 'GNU General Public License v3.0 (licenses/this project (GPL-3.0).txt)'; Authors = 'nefariousjosiah'
                Required = @('svr2007.exe', 'svr2007_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll') }
    '2008' = @{ Sha256 = '66121834227c255017b7d2819e4e58d9a3dcc6b2abd5db2629430fd4a95df77f'; Name = 'SVR2008-NATIVE'; Version = 'v3.2'
                Repo = 'https://github.com/nefariousjosiah/WWE-SVR2008-RECOMP'; Commit = 'aeb3ebd00fd5320c22e43ceddbf9623c997fa59d'
                License = 'GNU General Public License v3.0 (licenses/this project (GPL-3.0).txt)'; Authors = 'nefariousjosiah'
                Required = @('svr2008.exe', 'svr2008_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll') }
    '2009' = @{ Sha256 = 'f6ec9f3779c2ed5afe2a5b622786790b583ffd0993ac742c145c3ef74978aff5'; Name = 'SVR2009-NATIVE'; Version = 'v4.2'
                Repo = 'https://github.com/nefariousjosiah/WWE-SVR2009-RECOMP'; Commit = 'ed23ae7171a990a613983a9aa3c6850d78e077c5'
                License = 'GNU General Public License v3.0 (licenses/this project (GPL-3.0).txt)'; Authors = 'nefariousjosiah'
                Required = @('svr2009.exe', 'svr2009_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll') }
    '2010' = @{ Sha256 = '96379da20a707602ced8e29f93995a5bea72f89d6173619f39576aeb5a663f1f'; Name = 'SVR2010-NATIVE'; Version = 'v3.3'
                Repo = 'https://github.com/nefariousjosiah/WWE-SVR2010-RECOMP'; Commit = 'e9e8bc622f21cf0232bdbc8b65458a71bea022fc'
                License = 'GNU General Public License v3.0 (licenses/this project (GPL-3.0).txt)'; Authors = 'nefariousjosiah'
                Required = @('svr2010.exe', 'svr2010_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll') }
    '2011' = @{ Sha256 = '71ca02804841976601283f54e2cf87e37688e94bfc64a6dff5a40f4b0845b50e'; Name = 'SvR2011-PC'; Version = 'v2.2.9'
                Repo = 'https://github.com/KaikoClanworth1/wwe-svr2011-pc'; Commit = 'f57cdce4f555dae93e02ddb89546913ecd63e36a'
                License = 'MIT (LICENSE-SvR2011-port.txt); componentes LGPL-2.1 e de terceiros em Third-party notices.txt'
                Authors = 'KaikoClanworth1 e contribuidores do SvR 2011 PC port'
                Required = @('svr2011.exe', 'SvR2011 Launcher.exe', 'SvR2011 Updater.exe', 'rexruntime.dll', 'rexgpu-xenos.dll', 'rexffmpeg.dll', 'rexmspack.dll') }
}
