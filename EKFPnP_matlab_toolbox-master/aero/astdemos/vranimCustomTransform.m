function [customTrans,customRot] = vranimCustomTransform(trans,rot)
%VRANIMCUSTOMTRANSFORM Perform a coordinate transform
%

% Copyright 2006-2007 The MathWorks, Inc.
% $Revision: 1.1.6.2 $ $Date: 2007/12/06 13:24:25 $

%--- Correct translation for asttkoff model

customTrans = trans([2 1 3]).*[1 -1 -1];
customRot   = rot;

%[EOF] vranimcustomTransform.m