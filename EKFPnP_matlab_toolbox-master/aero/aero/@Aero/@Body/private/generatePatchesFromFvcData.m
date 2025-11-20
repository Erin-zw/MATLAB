function generatePatchesFromFvcData(ax,h)
%GENERATEPATCHESFROMFVCDATA uses face-vertex-color data
%
% Generates patches from input face-vertex-color data and places 
% them under a single hgtransform for motion control.
% 

% Copyright 2004-2006 The MathWorks, Inc.
% $Revision: 1.1.6.3 $ $Date: 2006/12/12 23:45:07 $

%--- Make an HG Transform to hold/control the patches

h.ViewingTransform = hgtransform('Parent', ax);

%--- Use a face/vertex convention since patches can't be serialized

fvc = h.Geometry.FaceVertexColorData;
if isempty(fvc)
    warning('Aero:Body:NoGeometryDefined','Body geometry has not been defined, try using the load method');
else
    h.PatchHandles = zeros(numel(fvc),1);

    for m=1:numel(fvc)
        
        if isempty(fvc(m).faces)
            h.PatchHandles(m) = [];
        else
            %--- If there is no alpha data, set alpha=1 (opaque in HG)
            if ~isfield(fvc(m),'alpha') || isempty(fvc(m).alpha)
                numFaces = size(fvc(m).faces,1);
                fvc(m).alpha = ones(numFaces, 1);
            end

            %--- Build one patch object for each face-vertex set
            %
            h.PatchHandles(m) = patch( ...
                'Faces',               fvc(m).faces, ...
                'Vertices',            fvc(m).vertices, ...
                'FaceVertexCData',     fvc(m).cdata, ...
                'FaceColor',           'flat', ...
                'FaceLighting',        'phong', ...
                'AlphaDataMapping',    'none', ...
                'FaceVertexAlphaData', fvc(m).alpha, ...
                'FaceAlpha',           'flat', ...
                'Parent',              h.ViewingTransform ...
                );
        end
    end
end

end

%[EOF] generatePatchesFromFvcData.m
