# A unica lista de versoes dos ports: o pacote, os SOURCE.txt, as novidades e as conferencias saem daqui.
# Releases Windows oficiais dos ports (SHA-256 confirmados na API do GitHub; ver BUILD.md) e a fonte correspondente.
$portReleases = [ordered]@{
    '2007' = @{ Sha256 = 'd5e4bb9910707ace06939f3394b2ee9177d8d0dd8fff0cd75685b6c96625aa9f'; Name = 'SVR2007-NATIVE'; Version = 'v3.3'
                Repo = 'https://github.com/nefariousjosiah/WWE-SVR2007-RECOMP'; Commit = '0d22fa0f250f7071866145a59ec21fef4c5d5abf'
                License = 'GNU General Public License v3.0 (licenses/this project (GPL-3.0).txt)'; Authors = 'nefariousjosiah'
                Required = @('svr2007.exe', 'svr2007_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll') }
    '2008' = @{ Sha256 = 'f8ab45a2c6615fbf5a50c1fda572552f7f75242488dd5d7df1797761a85e648a'; Name = 'SVR2008-NATIVE'; Version = 'v3.3'
                Repo = 'https://github.com/nefariousjosiah/WWE-SVR2008-RECOMP'; Commit = '2d9623c437526d3d59ed9ef1ee2ae65b0b9cabf9'
                License = 'GNU General Public License v3.0 (licenses/this project (GPL-3.0).txt)'; Authors = 'nefariousjosiah'
                Required = @('svr2008.exe', 'svr2008_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll') }
    '2009' = @{ Sha256 = 'b47b1cb3cf29df7e5cc242872715f6235f47e4050855ec227269e0e5fdaef26a'; Name = 'SVR2009-NATIVE'; Version = 'v4.3'
                Repo = 'https://github.com/nefariousjosiah/WWE-SVR2009-RECOMP'; Commit = '7578a6806eb307ab56e6e104f6e171ea0b0ab2dc'
                License = 'GNU General Public License v3.0 (licenses/this project (GPL-3.0).txt)'; Authors = 'nefariousjosiah'
                Required = @('svr2009.exe', 'svr2009_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll') }
    '2010' = @{ Sha256 = 'd5e225c179cffbe1be88a93b989d454a973b1921a9074a9701c80a2c6f69552a'; Name = 'SVR2010-NATIVE'; Version = 'v3.4'
                Repo = 'https://github.com/nefariousjosiah/WWE-SVR2010-RECOMP'; Commit = 'c24baed07548c39c38679ba8eaa6638fba569719'
                License = 'GNU General Public License v3.0 (licenses/this project (GPL-3.0).txt)'; Authors = 'nefariousjosiah'
                Required = @('svr2010.exe', 'svr2010_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll') }
    '2011' = @{ Sha256 = '20ab5714cb89bab4af7e4e350ab3050a9be0133230b84987887e954894c6b4dc'; Name = 'SvR2011-PC'; Version = 'v2.3.0'
                Repo = 'https://github.com/KaikoClanworth1/wwe-svr2011-pc'; Commit = '7d8b6ec30da688d3ab4fe134cee611ce75d89811'
                License = 'MIT (LICENSE-SvR2011-port.txt); componentes LGPL-2.1 e de terceiros em Third-party notices.txt'
                Authors = 'KaikoClanworth1 e contribuidores do SvR 2011 PC port'
                Required = @('svr2011.exe', 'SvR2011 Launcher.exe', 'SvR2011 Updater.exe', 'rexruntime.dll', 'rexgpu-xenos.dll', 'rexffmpeg.dll', 'rexmspack.dll') }
}
