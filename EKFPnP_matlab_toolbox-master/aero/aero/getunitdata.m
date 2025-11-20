function ConvertStruct = getunitdata( mtype )
% GETUNITDATA internal function retrieving data structure for unit
% conversion. 
  
%   Copyright 2000-2006 The MathWorks, Inc.
%   $Revision: 1.1.6.1 $  $Date: 2006/04/20 17:44:58 $

error(nargoutchk(0,1, nargout,'struct'));

% load unit conversion data structure
ConvertStruct = aeroconvertdata(mtype);
