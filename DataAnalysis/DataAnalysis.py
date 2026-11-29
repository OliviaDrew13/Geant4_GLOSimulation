import numpy as np
import matplotlib.pyplot as plt
import pandas as pd

# any number more/less than \pm 10^2 gets put into standard form
plt.rcParams['axes.formatter.limits'] = [-2, 2]
# forces the graph axis to go between numbers at the start and end
plt.rcParams['axes.autolimit_mode'] = 'round_numbers'

#figure size stuff to mess with while plotting later
plt.rcParams.update({'font.size': 12})
#plt.rcParams['font.family'] = 'Times New Roman'

def plotting2D(x, y, axisL, types, labels = None, title = None, grid = True, pointSize = 12, rot = False, save = False):
    """
    A multipurpose plotting function for 2D plotting. 

    Parameters
    ----------
    x : list
        An array of values for the x axis, 2D x will result in multiple lines on the same graph if the correct types are provided
    y : list
        An array of values for the x axis, 2D x will result in multiple lines on the same graph if the correct types are provided
    axisL : list
        The x and y axis labels
    types : list
        A list of the plot types for each dataset, "s" plots as scatter, "l" plots as line. The number of plot types must match the number of lines to plot.
    labels : list, optional
        An array of the data labels, plots the legend. If used, there must be a label for all passed in data. The default is None.
    title : string, optional
        Plot title. The default is None.
    grid : Boolean, optional
        False turns of the grid. The default is True.

    Returns
    -------
    None.

    """
    
    #determines the number of y dimensions
    dimensions = len(types)
    typeCheck = type(None)
    fig, ax = plt.subplots()
    
    #isinstance(x, typeCheck) returns False if they are not the same type
    
    #if a single plot of a single line
    if dimensions == 1:
        #plotting line graph
        if types[0] == "l":
            #adding a label if required
            if not(isinstance(labels, typeCheck)):
                ax.plot(x, y, label = labels[0], lw=1)
            #else just plotting
            else:
                ax.plot(x, y, lw=1)
        elif types[0] == "s":
            #plotting a scatter graph
            if not(isinstance(labels, typeCheck)): #adding a label if required
                ax.scatter(x, y, label = labels[0], marker = "D", s=pointSize)
            else: #else just plotting
                ax.scatter(x, y, marker = "D", s=pointSize)
            
    else: #else plotting as many as is called for
        for i in range(len(y)):
            if types[i] == "l": #plotting a line graph
                if not(isinstance(labels, typeCheck)): #with labels
                    ax.plot(x[i], y[i], label = labels[i])
                else: #without labels
                    ax.plot(x[i], y[i])
            elif types[i] == "s":
                #plotting a scatter graphs
                if not(isinstance(labels, typeCheck)):#with labels
                    ax.scatter(x[i], y[i], label = labels[i], marker = "D", s= pointSize)
                else:#without labels
                    ax.scatter(x[i], y[i], marker = "D", s=pointSize)
                
    #adding a legend if required
    if not(isinstance(labels, typeCheck)):
        ax.legend()
    
    #adding a title if required
    if not(isinstance(title, typeCheck)):
        ax.set_title(title)
    
        
    #adding the grid
    if grid == True:
        ax.grid(which='major', color='k', linestyle='-', linewidth=0.6, alpha = 0.6)
        ax.grid(which='minor', color='k', linestyle='--', linewidth=0.4, alpha = 0.4)
        ax.minorticks_on()
    
    #setting the axis labels
    ax.set_xlabel(axisL[0])
    ax.set_ylabel(axisL[1])
    
    #rotates the x axis labels when required
    if rot != False:
        ax.tick_params("x", rotation=rot)
    
    #adding in a save mechanism
    if save != False:
        fig.savefig(save, bbox_inches='tight')
    
    


#file paths
dataFilePath = "/home/samuel/Documents/Dissertation/Geant4_GLOSimulation/DataAnalysis/Data_CsI/"
dataFileNames = ["CsI_Data_0_nt_EventData.csv", "CsI_Data_0_nt_PhotonTracks_ITO.csv", "CsI_Data_0_nt_PhotonTracks_Scint.csv", "CsI_Data_0_nt_PhotonTracks_Si.csv"]

#data headers
#goes from 0 to 17
mainDataHeaders = ["Event", "GammaE", "TotEScint", "EScint_C", "EScint_PE", "EScint_Op", "TotEGlass", "EGlass_Op", "TotEITO", "EITO_Op", "TotESi", "ESi_Op", "TotE_Al", "TotScintPhotons", "ScintPhotons_Scint", "ScintPhotons_Glass", "ScintPhotons_ITO", "ScintPhotons_Si"]
photonTrackHeaders = ["Event", "TrackID", "PhotonEnergy"]

#data import
mainDataDf = pd.read_csv(dataFilePath + dataFileNames[0], sep = ",",names = mainDataHeaders, header = None, index_col = 0, skiprows = 22)
photonTracksITODf = pd.read_csv(dataFilePath + dataFileNames[1], sep = ",", names = photonTrackHeaders, header = None, skiprows = 7)
photonTracksScintDf = pd.read_csv(dataFilePath + dataFileNames[2], sep = ",", names = photonTrackHeaders, header = None, skiprows = 7)
photonTracksSiDf = pd.read_csv(dataFilePath + dataFileNames[3], sep = ",", names = photonTrackHeaders, header = None, skiprows = 7)

a = 13
fig2, ax2 = plt.subplots()
ax2.hist(mainDataDf[mainDataHeaders[a]], bins = 100)
ax2.grid(which='major', color='k', linestyle='-', linewidth=0.6, alpha = 0.6)
ax2.grid(which='minor', color='k', linestyle='--', linewidth=0.4, alpha = 0.4)
ax2.minorticks_on()
ax2.set_xlabel("Number of Scintillation Photons Prodcuced (MeV)")
ax2.set_ylabel("Count")
ax2.set_yscale("log")
#ax2.set_title(f"Histogram of {mainDataHeaders[a]}")
fig2.savefig("TotScintPhotons", bbox_inches="tight")

totalOpPhotAbs = np.sum(mainDataDf[mainDataHeaders[13]])
opPhotScintAbs = np.sum(mainDataDf[mainDataHeaders[14]])
opPhotGlassAbs = np.sum(mainDataDf[mainDataHeaders[15]])
opPhotITOAbs = np.sum(mainDataDf[mainDataHeaders[16]])
opPhotSiAbs = np.sum(mainDataDf[mainDataHeaders[17]])

percOpPhotAbsSi = (opPhotSiAbs/totalOpPhotAbs)*100
percOpPhotAbsOther = ((opPhotScintAbs + opPhotGlassAbs + opPhotITOAbs)/totalOpPhotAbs)*100

print(np.sum(mainDataDf[mainDataHeaders[a]]))
print(mainDataHeaders[a])

print(f"Percentage of scintillation photons absorbed by silicon: {percOpPhotAbsSi}")
print(f"Percentage of scintillation photons absorbed by other materials: {percOpPhotAbsOther}")
print(f"Percentage of scintillation photons not absorbed at all: {100 - percOpPhotAbsSi -percOpPhotAbsOther }")
