; Installeur Windows Durum Labs (Room Labs Audio)
; Pose lui-même le VST3 dans C:\Program Files\Common Files\VST3 (dossier scanné par FL Studio, Ableton, Reaper…)
; Compilé par la CI : iscc /DAppVersion=x.y.z installer\windows\DurumLabs.iss

#define AppName "Durum Labs"
#ifndef AppVersion
  #define AppVersion "0.0.0"
#endif
#define BuildDir "..\..\build\DurumLabs_artefacts\Release"

[Setup]
AppId={{B6E1F3C2-7A4D-4E8B-9C21-5D3A7F90E1B4}
AppName={#AppName}
AppVersion={#AppVersion}
AppVerName={#AppName} {#AppVersion}
AppPublisher=Room Labs Audio
AppPublisherURL=https://7throomacademy.fr
VersionInfoVersion={#AppVersion}
VersionInfoCompany=Room Labs Audio
VersionInfoDescription=Installeur {#AppName}
DefaultDirName={autopf}\Room Labs Audio\Durum Labs
DefaultGroupName=Room Labs Audio\Durum Labs
DisableProgramGroupPage=yes
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir=..\..\dist
OutputBaseFilename=Installer-DurumLabs-{#AppVersion}
SetupIconFile=DurumLabs.ico
UninstallDisplayIcon={app}\DurumLabs.ico
UninstallDisplayName={#AppName} (Room Labs Audio)
WizardStyle=modern
WizardImageFile=wizard.bmp,wizard_2x.bmp
WizardSmallImageFile=wizard_small.bmp,wizard_small_2x.bmp
Compression=lzma2/max
SolidCompression=yes
CloseApplications=yes
RestartApplications=no

[Languages]
Name: "fr"; MessagesFile: "compiler:Languages\French.isl"
Name: "en"; MessagesFile: "compiler:Default.isl"

[CustomMessages]
fr.CompVst3=Plugin VST3 (FL Studio, Ableton, Reaper, Studio One…)
en.CompVst3=VST3 plugin (FL Studio, Ableton, Reaper, Studio One…)
fr.CompApp=Application autonome (jouer sans logiciel de musique)
en.CompApp=Standalone application (play without a DAW)
fr.LaunchApp=Lancer Durum Labs maintenant
en.LaunchApp=Launch Durum Labs now
fr.FlHint=Le plugin est installé dans C:\Program Files\Common Files\VST3.%nDans FL Studio : Options > Manage plugins > Find installed plugins.
en.FlHint=The plugin is installed in C:\Program Files\Common Files\VST3.%nIn FL Studio: Options > Manage plugins > Find installed plugins.

[Types]
Name: "full"; Description: "Installation complète"
Name: "custom"; Description: "Installation personnalisée"; Flags: iscustom

[Components]
Name: "vst3"; Description: "{cm:CompVst3}"; Types: full custom; Flags: fixed
Name: "app"; Description: "{cm:CompApp}"; Types: full

[InstallDelete]
; anciennes copies faites à la main (zip copié tel quel, mauvais dossiers)
Type: filesandordirs; Name: "{commoncf64}\VST3\DurumLabs-Windows"
Type: filesandordirs; Name: "{commoncf64}\VST3\Durum Labs.vst3"
Type: filesandordirs; Name: "{localappdata}\Programs\Common\VST3\Durum Labs.vst3"

[Files]
Source: "{#BuildDir}\VST3\Durum Labs.vst3\*"; DestDir: "{commoncf64}\VST3\Durum Labs.vst3"; Components: vst3; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#BuildDir}\Standalone\Durum Labs.exe"; DestDir: "{app}"; Components: app; Flags: ignoreversion
Source: "DurumLabs.ico"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\Durum Labs"; Filename: "{app}\Durum Labs.exe"; IconFilename: "{app}\DurumLabs.ico"; Components: app
Name: "{autodesktop}\Durum Labs"; Filename: "{app}\Durum Labs.exe"; IconFilename: "{app}\DurumLabs.ico"; Components: app
Name: "{group}\Désinstaller Durum Labs"; Filename: "{uninstallexe}"

[UninstallDelete]
Type: filesandordirs; Name: "{commoncf64}\VST3\Durum Labs.vst3"

[Run]
Filename: "{app}\Durum Labs.exe"; Description: "{cm:LaunchApp}"; Components: app; Flags: postinstall nowait skipifsilent unchecked

[Code]
procedure CurPageChanged(CurPageID: Integer);
begin
  if CurPageID = wpFinished then
    WizardForm.FinishedLabel.Caption := WizardForm.FinishedLabel.Caption + #13#10#13#10 + ExpandConstant('{cm:FlHint}');
end;

function InitializeSetup(): Boolean;
begin
  Result := True;
end;

procedure CurStepChanged(CurStep: TSetupStep);
begin
  if (CurStep = ssPostInstall) and not DirExists(ExpandConstant('{commoncf64}\VST3\Durum Labs.vst3\Contents\x86_64-win')) then
    MsgBox('Attention : le plugin VST3 n''a pas été trouvé après l''installation.', mbError, MB_OK);
end;
